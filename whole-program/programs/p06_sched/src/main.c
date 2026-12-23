#include "core.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_all(size_t *out_len)
{
    size_t cap = 4096, len = 0;
    char *buf = (char *)malloc(cap);
    if (buf == NULL) return NULL;
    for (;;) {
        size_t n;
        if (len == cap) {
            char *nb;
            cap *= 2;
            nb = (char *)realloc(buf, cap);
            if (nb == NULL) { free(buf); return NULL; }
            buf = nb;
        }
        n = fread(buf + len, 1, cap - len, stdin);
        len += n;
        if (n == 0) break;
    }
    *out_len = len;
    return buf;
}

static int parse_int(const char *s, int *out)
{
    char *ep = NULL;
    long v;
    if (s == NULL || *s == '\0') return 0;
    v = strtol(s, &ep, 10);
    if (ep == s || *ep != '\0' || v < -2147483647L || v > 2147483647L) return 0;
    *out = (int)v;
    return 1;
}

int main(void)
{
    size_t len = 0, pos = 0;
    char *text = read_all(&len);
    int lineno = 0, rc = 0;

    if (text == NULL) {
        puts("ERR mem");
        return 3;
    }

    while (pos < len) {
        char *line, *tok[8];
        size_t ntok = 0, i;
        char *p;

        lineno++;
        line = text + pos;
        while (pos < len && text[pos] != '\n') pos++;
        if (pos < len) { text[pos] = '\0'; pos++; }
        {
            size_t ll = strlen(line);
            if (ll > 0 && line[ll - 1] == '\r') line[ll - 1] = '\0';
        }

        p = line;
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\0' || *p == '#') continue;

        p = line;
        while (*p != '\0' && ntok < 8) {
            while (*p == ' ' || *p == '\t') p++;
            if (*p == '\0') break;
            tok[ntok++] = p;
            while (*p != '\0' && *p != ' ' && *p != '\t') p++;
            if (*p != '\0') *p++ = '\0';
        }
        if (ntok != 6 || strcmp(tok[0], "task") != 0) {
            printf("ERR task %d\n", lineno);
            rc = 2; goto out;
        }
        {
            int prio, burst, se, sf, st;
            if (!parse_int(tok[2], &prio) || !parse_int(tok[3], &burst)
                || !parse_int(tok[4], &se) || !parse_int(tok[5], &sf)) {
                printf("ERR task %d\n", lineno);
                rc = 2; goto out;
            }
            st = sched_add(tok[1], prio, burst, se, sf);
            if (st == 0) {
                printf("ERR task %d\n", lineno);
                rc = 2; goto out;
            }
            if (st < 0) {
                printf("ERR task %d\n", lineno);
                rc = 2; goto out;
            }
            (void)i;
        }
    }

    if (!sched_run()) {
        puts("ERR mem");
        rc = 3;
    }

out:
    free(text);
    return rc;
}
