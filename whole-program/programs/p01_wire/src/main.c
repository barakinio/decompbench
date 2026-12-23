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

static int do_enc(void)
{
    size_t inlen = 0, pos = 0, lineno = 0;
    uint8_t *in = read_all(&inlen);
    uint8_t *out = (uint8_t *)malloc(WIRE_MAX_PAYLOAD + 8);
    uint8_t *payload = (uint8_t *)malloc(WIRE_MAX_PAYLOAD);
    int rc = 0;

    if (in == NULL || out == NULL || payload == NULL) {
        free(in); free(out); free(payload);
        puts("ERR mem");
        return 3;
    }

    while (pos < inlen) {
        size_t start = pos, end, t, ntok = 0;
        char *tok[6];
        size_t toklen[6];
        unsigned long v;
        char *ep;

        lineno++;
        while (pos < inlen && in[pos] != '\n') pos++;
        end = pos;
        if (pos < inlen) pos++; /* skip newline */
        if (end > start && in[end - 1] == '\r') end--;
        if (end == start) continue; /* blank line */

        /* split on spaces */
        t = start;
        while (t < end && ntok < 6) {
            while (t < end && in[t] == ' ') t++;
            if (t >= end) break;
            tok[ntok] = (char *)&in[t];
            toklen[ntok] = 0;
            while (t < end && in[t] != ' ') { toklen[ntok]++; t++; }
            ntok++;
        }
        if (ntok != 4) {
            printf("ERR line %lu\n", (unsigned long)lineno);
            rc = 2; goto done;
        }

        /* TYPE */
        tok[0][toklen[0]] = '\0';
        v = strtoul(tok[0], &ep, 10);
        if (*ep != '\0' || toklen[0] == 0 || v > 5) {
            printf("ERR line %lu\n", (unsigned long)lineno);
            rc = 2; goto done;
        }
        {
            unsigned long type = v;
            unsigned long urgent, ack;
            size_t plen = 0, i;

            tok[1][toklen[1]] = '\0';
            urgent = strtoul(tok[1], &ep, 10);
            if (*ep != '\0' || toklen[1] == 0 || urgent > 1) {
                printf("ERR line %lu\n", (unsigned long)lineno); rc = 2; goto done;
            }
            tok[2][toklen[2]] = '\0';
            ack = strtoul(tok[2], &ep, 10);
            if (*ep != '\0' || toklen[2] == 0 || ack > 1) {
                printf("ERR line %lu\n", (unsigned long)lineno); rc = 2; goto done;
            }

            /* restore token terminators for hex parsing */
            if (!(toklen[3] == 1 && tok[3][0] == '-')) {
                if ((toklen[3] % 2) != 0 || toklen[3] / 2 > WIRE_MAX_PAYLOAD) {
                    printf("ERR line %lu\n", (unsigned long)lineno); rc = 2; goto done;
                }
                plen = toklen[3] / 2;
                for (i = 0; i < plen; ++i) {
                    int hi = hexval((unsigned char)tok[3][2 * i]);
                    int lo = hexval((unsigned char)tok[3][2 * i + 1]);
                    if (hi < 0 || lo < 0) {
                        printf("ERR line %lu\n", (unsigned long)lineno); rc = 2; goto done;
                    }
                    payload[i] = (uint8_t)((hi << 4) | lo);
                }
            }
            {
                size_t flen = wire_encode((uint8_t)type, (uint8_t)urgent, (uint8_t)ack,
                                          payload, plen, out);
                if (flen == 0) {
                    printf("ERR line %lu\n", (unsigned long)lineno); rc = 2; goto done;
                }
                fwrite(out, 1, flen, stdout);
            }
        }
    }

done:
    free(in); free(out); free(payload);
    return rc;
}

static int do_dec(void)
{
    size_t len = 0, pos = 0;
    uint8_t *in = read_all(&len);
    uint8_t *payload = (uint8_t *)malloc(WIRE_MAX_PAYLOAD);
    int rc = 0;

    if (in == NULL || payload == NULL) {
        free(in); free(payload);
        puts("ERR mem");
        return 3;
    }

    while (pos < len) {
        size_t consumed = 0, plen = 0, i;
        uint8_t type = 0, flags = 0;
        int st = wire_decode(in + pos, len - pos, &consumed, &type, &flags, payload, &plen);

        if (st != WIRE_OK) {
            const char *msg = "ERR hdr";
            int code = 2;
            if (st == WIRE_E_TYPE)  { msg = "ERR type";  code = 2; }
            if (st == WIRE_E_TRUNC) { msg = "ERR trunc"; code = 4; }
            if (st == WIRE_E_CRC)   { msg = "ERR crc";   code = 3; }
            if (st == WIRE_E_LEN)   { msg = "ERR len";   code = 5; }
            puts(msg);
            rc = code;
            goto done;
        }

        printf("type=%u flags=%u len=%zu data=", (unsigned)type, (unsigned)flags, plen);
        if (plen == 0) {
            putchar('-');
        } else {
            for (i = 0; i < plen; ++i) {
                printf("%02x", (unsigned)payload[i]);
            }
        }
        putchar('\n');
        pos += consumed;
    }

done:
    free(in); free(payload);
    return rc;
}

int main(int argc, char **argv)
{
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
#endif
    if (argc == 2 && strcmp(argv[1], "enc") == 0) {
        return do_enc();
    }
    if (argc == 2 && strcmp(argv[1], "dec") == 0) {
        return do_dec();
    }
    puts("ERR usage");
    return 2;
}
