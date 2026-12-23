#include "core.h"
#include "plat_win.h"

#include <limits.h>
#include <setjmp.h>

#define EXC_MAX_DEPTH 24

typedef struct {
    const char *s;
    size_t len;
    size_t pos;
    int depth;
    jmp_buf jb;
    const char *errname;
    long erroff;
    int errcode;
    long value;
} exc_parser;

static void exc_fail(exc_parser *p, const char *name, int code, size_t off)
{
    p->errname = name;
    p->errcode = code;
    p->erroff = (long)off;
    longjmp(p->jb, 1);
}

static void exc_ws(exc_parser *p)
{
    while (p->pos < p->len && (p->s[p->pos] == ' ' || p->s[p->pos] == '\t')) {
        p->pos++;
    }
}

static long exc_expr(exc_parser *p);

static long exc_factor(exc_parser *p)
{
    long v;

    if (++p->depth > EXC_MAX_DEPTH) {
        p->depth--;
        exc_fail(p, "depth", 4, p->pos);
    }
    exc_ws(p);
    if (p->pos >= p->len) {
        p->depth--;
        exc_fail(p, "syntax", 2, p->pos);
    }

    switch (p->s[p->pos]) {
    case '(': {
        p->pos++;
        v = exc_expr(p);
        exc_ws(p);
        if (p->pos >= p->len || p->s[p->pos] != ')') {
            p->depth--;
            exc_fail(p, "syntax", 2, p->pos);
        }
        p->pos++;
        break;
    }
    case '-':
        p->pos++;
        v = exc_factor(p);
        v = (long)(0UL - (unsigned long)v);
        break;
    case '+':
        p->pos++;
        v = exc_factor(p);
        break;
    case '@': {
        size_t start;
        unsigned long idx = 0;
        unsigned char byte = 0;
        p->pos++;
        exc_ws(p);
        start = p->pos;
        if (p->pos >= p->len || p->s[p->pos] < '0' || p->s[p->pos] > '9') {
            p->depth--;
            exc_fail(p, "syntax", 2, p->pos);
        }
        while (p->pos < p->len && p->s[p->pos] >= '0' && p->s[p->pos] <= '9') {
            idx = idx * 10u + (unsigned long)(p->s[p->pos] - '0');
            if (idx > 65535u) {
                p->depth--;
                exc_fail(p, "range", 6, start);
            }
            p->pos++;
        }
        if (!plat_peek((unsigned)idx, &byte)) {
            p->depth--;
            exc_fail(p, "fault", 5, start);
        }
        v = (long)byte;
        break;
    }
    default:
        if (p->s[p->pos] < '0' || p->s[p->pos] > '9') {
            p->depth--;
            exc_fail(p, "syntax", 2, p->pos);
        }
        {
            unsigned long n = 0;
            size_t start = p->pos;
            while (p->pos < p->len && p->s[p->pos] >= '0' && p->s[p->pos] <= '9') {
                n = n * 10u + (unsigned long)(p->s[p->pos] - '0');
                if (n > 65535u) {
                    p->depth--;
                    exc_fail(p, "range", 6, start);
                }
                p->pos++;
            }
            v = (long)n;
        }
        break;
    }

    p->depth--;
    return v;
}

static long exc_term(exc_parser *p)
{
    long a = exc_factor(p);

    for (;;) {
        size_t opos;
        char op;
        long b;
        exc_ws(p);
        if (p->pos >= p->len) {
            break;
        }
        op = p->s[p->pos];
        if (op != '*' && op != '/' && op != '%') {
            break;
        }
        opos = p->pos;
        p->pos++;
        b = exc_factor(p);
        if (op == '*') {
            a = (long)((unsigned long)a * (unsigned long)b);
        } else {
            if (b == 0) {
                exc_fail(p, "div0", 3, opos);
            }
            if (op == '/') {
                if (a == LONG_MIN && b == -1) {
                    a = LONG_MIN;
                } else {
                    a = a / b;
                }
            } else {
                if (a == LONG_MIN && b == -1) {
                    a = 0;
                } else {
                    a = a % b;
                }
            }
        }
    }
    return a;
}

static long exc_expr(exc_parser *p)
{
    long a = exc_term(p);

    for (;;) {
        size_t opos;
        char op;
        long b;
        exc_ws(p);
        if (p->pos >= p->len) {
            break;
        }
        op = p->s[p->pos];
        if (op != '+' && op != '-') {
            break;
        }
        opos = p->pos;
        (void)opos;
        p->pos++;
        b = exc_term(p);
        if (op == '+') {
            a = (long)((unsigned long)a + (unsigned long)b);
        } else {
            a = (long)((unsigned long)a - (unsigned long)b);
        }
    }
    return a;
}

int exc_eval_line(const char *line, size_t len, long *result, long *offset,
                  const char **errname)
{
    exc_parser p;

    p.s = line;
    p.len = len;
    p.pos = 0;
    p.depth = 0;
    p.errname = NULL;
    p.erroff = 0;
    p.errcode = 0;
    p.value = 0;

    if (setjmp(p.jb) != 0) {
        *offset = p.erroff;
        *errname = p.errname;
        return p.errcode;
    }

    p.value = exc_expr(&p);
    exc_ws(&p);
    if (p.pos != p.len) {
        exc_fail(&p, "syntax", 2, p.pos);
    }
    *result = p.value;
    *offset = 0;
    *errname = NULL;
    return 0;
}
