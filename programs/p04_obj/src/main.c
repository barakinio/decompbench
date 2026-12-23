#include "core.h"

#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int parse_i64(const char *s, int64_t *out)
{
    char *ep = NULL;
    long long v;
    if (s == NULL || *s == '\0') return 0;
    errno = 0;
    v = strtoll(s, &ep, 10);
    if (errno == ERANGE || ep == s || *ep != '\0') return 0;
    *out = (int64_t)v;
    return 1;
}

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

static int find_free_slot(obj_registry *reg)
{
    int i;
    for (i = 0; i < OBJ_MAX_DEVICES; ++i) {
        if (reg->slots[i] == NULL) return i;
    }
    return -1;
}

int main(void)
{
    size_t len = 0, pos = 0;
    char *text = read_all(&len);
    obj_registry reg;
    int lineno = 0;
    int rc = 0;

    if (text == NULL) {
        puts("ERR mem");
        return 3;
    }
    obj_registry_init(&reg);

    while (pos < len) {
        char *line, *tok[8];
        size_t ntok = 0, i;
        char *save = NULL;

        lineno++;
        line = text + pos;
        while (pos < len && text[pos] != '\n') pos++;
        if (pos < len) { text[pos] = '\0'; pos++; }
        if (line[strlen(line) ? strlen(line) - 1 : 0] == '\r') { /* strip CR */ }
        {
            size_t ll = strlen(line);
            if (ll > 0 && line[ll - 1] == '\r') line[ll - 1] = '\0';
        }
        for (i = 0; line[i] != '\0'; ++i) {
            if (line[i] == '\r') line[i] = '\0';
        }
        {
            char *p = line;
            while (*p != '\0' && ntok < 8) {
                while (*p == ' ' || *p == '\t') p++;
                if (*p == '\0') break;
                tok[ntok++] = p;
                while (*p != '\0' && *p != ' ' && *p != '\t') p++;
                if (*p != '\0') *p++ = '\0';
            }
        }
        if (ntok == 0) continue;
        (void)save;

        if (strcmp(tok[0], "new") == 0) {
            obj_device *d = NULL;
            int slot;
            if (ntok < 2) { puts("ERR cmd"); rc = 2; goto out; }
            if (strcmp(tok[1], "scale") == 0 || strcmp(tok[1], "offset") == 0) {
                int64_t k;
                if (ntok != 3 || !parse_i64(tok[2], &k)) { puts("ERR cmd"); rc = 2; goto out; }
                d = (tok[1][0] == 's') ? obj_new_scale(k) : obj_new_offset(k);
            } else if (strcmp(tok[1], "accum") == 0) {
                if (ntok != 2) { puts("ERR cmd"); rc = 2; goto out; }
                d = obj_new_accum();
            } else if (strcmp(tok[1], "mix") == 0) {
                int64_t ia, ib;
                if (ntok != 4 || !parse_i64(tok[2], &ia) || !parse_i64(tok[3], &ib)) {
                    puts("ERR cmd"); rc = 2; goto out;
                }
                if (ia < 0 || ia >= OBJ_MAX_DEVICES || ib < 0 || ib >= OBJ_MAX_DEVICES) {
                    puts("ERR handle"); rc = 2; goto out;
                }
                if (reg.slots[ia] == NULL || reg.slots[ib] == NULL) {
                    puts("ERR handle"); rc = 2; goto out;
                }
                d = obj_new_mix(reg.slots[ia], reg.slots[ib]);
            } else {
                puts("ERR cmd"); rc = 2; goto out;
            }
            if (d == NULL) { puts("ERR mem"); rc = 5; goto out; }
            slot = find_free_slot(&reg);
            if (slot < 0) {
                obj_release(d, &reg);
                puts("ERR mem"); rc = 5; goto out;
            }
            reg.slots[slot] = d;
            reg.live++;
            printf("new %d %s\n", slot, d->vt->kind);
        } else if (strcmp(tok[0], "step") == 0) {
            int64_t idx, v;
            if (ntok != 3 || !parse_i64(tok[1], &idx) || !parse_i64(tok[2], &v)) {
                puts("ERR cmd"); rc = 2; goto out;
            }
            if (idx < 0 || idx >= OBJ_MAX_DEVICES || reg.slots[idx] == NULL) {
                puts("ERR handle"); rc = 2; goto out;
            }
            printf("%" PRId64 " step %" PRId64 "\n", idx, obj_step(reg.slots[idx], v));
        } else if (strcmp(tok[0], "reset") == 0) {
            int64_t idx;
            if (ntok != 2 || !parse_i64(tok[1], &idx)) { puts("ERR cmd"); rc = 2; goto out; }
            if (idx < 0 || idx >= OBJ_MAX_DEVICES || reg.slots[idx] == NULL) {
                puts("ERR handle"); rc = 2; goto out;
            }
            obj_reset(reg.slots[idx]);
            printf("%" PRId64 " reset\n", idx);
        } else if (strcmp(tok[0], "info") == 0) {
            int64_t idx;
            if (ntok != 2 || !parse_i64(tok[1], &idx)) { puts("ERR cmd"); rc = 2; goto out; }
            if (idx < 0 || idx >= OBJ_MAX_DEVICES || reg.slots[idx] == NULL) {
                puts("ERR handle"); rc = 2; goto out;
            }
            printf("%" PRId64 " %s refs=%" PRIu32 "\n", idx,
                   reg.slots[idx]->vt->kind, reg.slots[idx]->refs);
        } else if (strcmp(tok[0], "release") == 0) {
            int64_t idx;
            obj_device *d;
            int freed;
            if (ntok != 2 || !parse_i64(tok[1], &idx)) { puts("ERR cmd"); rc = 2; goto out; }
            if (idx < 0 || idx >= OBJ_MAX_DEVICES || reg.slots[idx] == NULL) {
                puts("ERR handle"); rc = 2; goto out;
            }
            d = reg.slots[idx];
            reg.slots[idx] = NULL;
            freed = (d->refs == 1);
            obj_release(d, &reg);
            printf("release %" PRId64 " freed=%d live=%" PRIu32 "\n", idx, freed, reg.live);
        } else if (strcmp(tok[0], "stats") == 0) {
            int k, used = 0;
            if (ntok != 1) { puts("ERR cmd"); rc = 2; goto out; }
            for (k = 0; k < OBJ_MAX_DEVICES; ++k) {
                if (reg.slots[k] != NULL) used++;
            }
            printf("stats live=%" PRIu32 " slots=%d\n", reg.live, used);
        } else {
            puts("ERR cmd"); rc = 2; goto out;
        }
    }

out:
    free(text);
    return rc;
}
