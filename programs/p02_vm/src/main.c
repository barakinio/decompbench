#include "core.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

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

static void put_u64(void *user, uint64_t value)
{
    (void)user;
    printf("%" PRIu64 "\n", value);
}

int main(int argc, char **argv)
{
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
#endif
    if (argc == 2 && strcmp(argv[1], "asm") == 0) {
        size_t n = 0;
        char *text = read_all(&n);
        uint8_t *out;
        int line = 0, big = 0;
        size_t m;

        if (text == NULL) {
            puts("ERR mem");
            return 3;
        }
        out = (uint8_t *)malloc(65536);
        if (out == NULL) {
            free(text);
            puts("ERR mem");
            return 3;
        }
        m = vm_assemble(text, n, out, 65536, &line, &big);
        if (m == 0 && (line != 0 || big)) {
            if (big) {
                puts("ERR big");
            } else {
                printf("ERR asm %d\n", line);
            }
            free(text);
            free(out);
            return 2;
        }
        fwrite(out, 1, m, stdout);
        free(text);
        free(out);
        return 0;
    }

    if (argc == 2 && strcmp(argv[1], "run") == 0) {
        size_t n = 0;
        char *code = read_all(&n);
        int st;

        if (code == NULL) {
            puts("ERR mem");
            return 3;
        }
        st = vm_run((const uint8_t *)code, n, put_u64, NULL);
        free(code);
        if (st != VM_OK) {
            const char *msg = "ERR op";
            int rc = 2;
            switch (st) {
            case VM_E_IP:    msg = "ERR ip";    rc = 4; break;
            case VM_E_STACK: msg = "ERR stack"; rc = 5; break;
            case VM_E_DIV:   msg = "ERR div";   rc = 6; break;
            case VM_E_CALL:  msg = "ERR call";  rc = 5; break;
            case VM_E_LOCAL: msg = "ERR local"; rc = 2; break;
            default:         msg = "ERR op";    rc = 2; break;
            }
            puts(msg);
            return rc;
        }
        return 0;
    }

    puts("ERR usage");
    return 2;
}
