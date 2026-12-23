#include "core.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

static uint8_t *read_all(size_t *out_len)
{
    size_t cap = 4096, len = 0;
    uint8_t *buf = (uint8_t *)malloc(cap);
    if (buf == NULL) return NULL;
    for (;;) {
        size_t n;
        if (len == cap) {
            uint8_t *nb;
            cap *= 2;
            nb = (uint8_t *)realloc(buf, cap);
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

int main(int argc, char **argv)
{
    size_t n = 0, out_len = 0;
    uint8_t *in, *out = NULL;
    int st, compress;

    if (argc != 2 || (strcmp(argv[1], "c") != 0 && strcmp(argv[1], "d") != 0)) {
        puts("ERR usage");
        return 2;
    }
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
#endif
    compress = (argv[1][0] == 'c');

    in = read_all(&n);
    if (in == NULL) {
        puts("ERR mem");
        return 3;
    }
    if (compress) {
        if (n > PACK_MAX_RAW) {
            free(in);
            puts("ERR len");
            return 3;
        }
        st = pack_compress(in, n, &out, &out_len);
    } else {
        st = pack_decompress(in, n, &out, &out_len);
    }
    free(in);

    if (st != PACK_OK) {
        const char *msg = "ERR code";
        int code = 4;
        switch (st) {
        case PACK_E_MAGIC: msg = "ERR magic"; code = 2; break;
        case PACK_E_TRUNC: msg = "ERR trunc"; code = 2; break;
        case PACK_E_LEN:   msg = "ERR len";   code = 3; break;
        case PACK_E_CODE:  msg = "ERR code";  code = 4; break;
        case PACK_E_MEM:   msg = "ERR mem";   code = 3; break;
        default: break;
        }
        puts(msg);
        return code;
    }

    if (out_len != 0) {
        fwrite(out, 1, out_len, stdout);
    }
    free(out);
    return 0;
}
