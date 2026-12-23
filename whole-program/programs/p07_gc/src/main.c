#include "core.h"

#include <inttypes.h>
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

static int parse_i64(const char *s, int64_t *out)
{
    char *ep = NULL;
    long long v;
    if (s == NULL || *s == '\0') return 0;
    v = strtoll(s, &ep, 10);
    if (ep == s || *ep != '\0') return 0;
    *out = (int64_t)v;
    return 1;
}

int main(void)
{
    size_t len = 0, pos = 0;
    char *text = read_all(&len);
    int rc = 0;

    if (text == NULL) {
        puts("ERR mem");
        return 3;
    }
    gc_init();

    while (pos < len) {
        char *line, *tok[8];
        size_t ntok = 0;
        char *p;

        line = text + pos;
        while (pos < len && text[pos] != '\n') pos++;
        if (pos < len) { text[pos] = '\0'; pos++; }
        {
            size_t ll = strlen(line);
            if (ll > 0 && line[ll - 1] == '\r') line[ll - 1] = '\0';
        }
        p = line;
        while (*p != '\0' && ntok < 8) {
            while (*p == ' ' || *p == '\t') p++;
            if (*p == '\0') break;
            tok[ntok++] = p;
            while (*p != '\0' && *p != ' ' && *p != '\t') p++;
            if (*p != '\0') *p++ = '\0';
        }
        if (ntok == 0) continue;

        if (strcmp(tok[0], "new") == 0) {
            int64_t slot, nchild, st;
            uint64_t id = 0;
            if (ntok != 3 || !parse_i64(tok[1], &slot) || !parse_i64(tok[2], &nchild)) {
                puts("ERR cmd"); rc = 2; goto out;
            }
            st = gc_alloc((int)slot, (int)nchild, &id);
            if (st == 0) { puts("ERR cmd"); rc = 2; goto out; }
            if (st < 0) { puts("ERR oom"); rc = 5; goto out; }
            printf("new %" PRId64 " id=%" PRIu64 "\n", slot, id);
        } else if (strcmp(tok[0], "set") == 0) {
            int64_t slot, v;
            if (ntok != 3 || !parse_i64(tok[1], &slot) || !parse_i64(tok[2], &v)
                || v < 0 || v > 0xFFFFFFFFLL) {
                puts("ERR cmd"); rc = 2; goto out;
            }
            if (!gc_set((int)slot, (uint32_t)v)) { puts("ERR slot"); rc = 2; goto out; }
        } else if (strcmp(tok[0], "get") == 0) {
            int64_t slot;
            uint32_t v = 0;
            if (ntok != 2 || !parse_i64(tok[1], &slot)) { puts("ERR cmd"); rc = 2; goto out; }
            if (!gc_get((int)slot, &v)) { puts("ERR slot"); rc = 2; goto out; }
            printf("get %" PRId64 " %" PRIu32 "\n", slot, v);
        } else if (strcmp(tok[0], "link") == 0) {
            int64_t slot, idx, target;
            int st;
            if (ntok != 4 || !parse_i64(tok[1], &slot) || !parse_i64(tok[2], &idx)
                || !parse_i64(tok[3], &target)) {
                puts("ERR cmd"); rc = 2; goto out;
            }
            st = gc_link((int)slot, (int)idx, (int)target);
            if (st == 0) { puts("ERR slot"); rc = 2; goto out; }
            if (st == -1) { puts("ERR child"); rc = 2; goto out; }
            if (st == -2) { puts("ERR target"); rc = 2; goto out; }
        } else if (strcmp(tok[0], "drop") == 0) {
            int64_t slot;
            if (ntok != 2 || !parse_i64(tok[1], &slot)) { puts("ERR cmd"); rc = 2; goto out; }
            if (!gc_drop((int)slot)) { puts("ERR slot"); rc = 2; goto out; }
            printf("drop %" PRId64 "\n", slot);
        } else if (strcmp(tok[0], "collect") == 0) {
            uint32_t marked = 0, freed = 0, live = 0;
            uint64_t bytes = 0, barriers = 0;
            if (ntok != 1) { puts("ERR cmd"); rc = 2; goto out; }
            gc_collect(&marked, &freed);
            gc_stat(&live, &bytes, &barriers);
            printf("collect marked=%" PRIu32 " freed=%" PRIu32 " live=%" PRIu32 " bytes=%" PRIu64 "\n",
                   marked, freed, live, bytes);
        } else if (strcmp(tok[0], "stat") == 0) {
            uint32_t live = 0;
            uint64_t bytes = 0, barriers = 0;
            if (ntok != 1) { puts("ERR cmd"); rc = 2; goto out; }
            gc_stat(&live, &bytes, &barriers);
            printf("stat live=%" PRIu32 " bytes=%" PRIu64 " barriers=%" PRIu64 "\n", live, bytes, barriers);
        } else {
            puts("ERR cmd"); rc = 2; goto out;
        }
    }

out:
    free(text);
    return rc;
}
