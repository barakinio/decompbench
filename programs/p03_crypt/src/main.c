#include "core.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

static int hexval(int c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static int parse_key(const char *s, uint64_t *out)
{
    size_t n = strlen(s), i;
    uint64_t v = 0;

    if (n == 0 || n > 16) return 0;
    for (i = 0; i < n; ++i) {
        int h = hexval((unsigned char)s[i]);
        if (h < 0) return 0;
        v = (v << 4) | (uint64_t)h;
    }
    *out = v;
    return 1;
}

static unsigned char *read_all(size_t *out_len)
{
    size_t cap = 4096, len = 0;
    unsigned char *buf = (unsigned char *)malloc(cap);
    if (buf == NULL) return NULL;
    for (;;) {
        size_t n;
        if (len == cap) {
            unsigned char *nb;
            cap *= 2;
            nb = (unsigned char *)realloc(buf, cap);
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

static uint64_t load_le64(const unsigned char *p)
{
    uint64_t v = 0;
    int i;
    for (i = 7; i >= 0; --i) v = (v << 8) | (uint64_t)p[i];
    return v;
}

static void store_le64(unsigned char *p, uint64_t v)
{
    int i;
    for (i = 0; i < 8; ++i) {
        p[i] = (unsigned char)(v & 0xFFu);
        v >>= 8;
    }
}

static int do_crypt(int decrypt, const char *keyhex)
{
    uint64_t key = 0;
    size_t len = 0, pos = 0;
    unsigned char *in, *out, blk[8];
    size_t outcap;

    if (!parse_key(keyhex, &key)) {
        puts("ERR key");
        return 2;
    }
    if (decrypt && 1) { /* length check happens after reading */ }

    in = read_all(&len);
    if (in == NULL) {
        puts("ERR mem");
        return 3;
    }
    if (decrypt && (len % 8) != 0) {
        free(in);
        puts("ERR len");
        return 3;
    }

    outcap = ((len + 7) / 8) * 8;
    out = (unsigned char *)malloc(outcap == 0 ? 1 : outcap);
    if (out == NULL) {
        free(in);
        puts("ERR mem");
        return 3;
    }

    while (pos < outcap) {
        uint64_t v;
        size_t i;
        for (i = 0; i < 8; ++i) {
            blk[i] = (pos + i < len) ? in[pos + i] : 0;
        }
        v = load_le64(blk);
        v = decrypt ? crypt_block_decrypt(key, v) : crypt_block_encrypt(key, v);
        store_le64(out + pos, v);
        pos += 8;
    }

    if (outcap != 0) {
        fwrite(out, 1, outcap, stdout);
    }
    free(in);
    free(out);
    return 0;
}

int main(int argc, char **argv)
{
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
#endif
    if (argc == 3 && strcmp(argv[1], "enc") == 0) {
        return do_crypt(0, argv[2]);
    }
    if (argc == 3 && strcmp(argv[1], "dec") == 0) {
        return do_crypt(1, argv[2]);
    }
    if (argc == 4 && strcmp(argv[1], "pow") == 0) {
        crypt_u128 base, exp, res;
        char hex[40];
        if (!crypt_u128_from_hex(argv[2], &base) || !crypt_u128_from_hex(argv[3], &exp)) {
            puts("ERR hex");
            return 2;
        }
        crypt_powmod(&base, &exp, &res);
        crypt_u128_to_hex(&res, hex);
        puts(hex);
        return 0;
    }
    puts("ERR usage");
    return 2;
}
