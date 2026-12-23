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

int main(void)
{
    size_t len = 0, pos = 0;
    char *text = read_all(&len);
    int exit_code = 0;
    int got_error = 0;

    if (text == NULL) {
        puts("ERR mem");
        return 3;
    }

    while (pos < len) {
        size_t start = pos, end;
        long result = 0, offset = 0;
        const char *errname = NULL;
        int st;

        while (pos < len && text[pos] != '\n') pos++;
        end = pos;
        if (pos < len) pos++;
        if (end > start && text[end - 1] == '\r') end--;

        st = exc_eval_line(text + start, end - start, &result, &offset, &errname);
        if (st == 0) {
            printf("%ld\n", result);
        } else {
            printf("ERR %s %ld\n", errname, offset);
            if (!got_error) {
                got_error = 1;
                exit_code = st;
            }
        }
    }

    free(text);
    return exit_code;
}
