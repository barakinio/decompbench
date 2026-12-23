#include "core.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DSP_MAX_SAMPLES 100000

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

static int parse_i16_token(const char *s, size_t n, int16_t *out)
{
    char tmp[24];
    char *ep = NULL;
    long v;
    if (n == 0 || n >= sizeof(tmp)) return 0;
    memcpy(tmp, s, n);
    tmp[n] = '\0';
    v = strtol(tmp, &ep, 10);
    if (ep == tmp || *ep != '\0') return 0;
    if (v < -32768 || v > 32767) return 0;
    *out = (int16_t)v;
    return 1;
}

/* Parse up to max samples from text. Returns count, or -1 on bad token,
 * or -2 if more than max tokens. */
static long parse_samples(const char *text, size_t len, int16_t *out, long max)
{
    size_t i = 0;
    long count = 0;

    while (i < len) {
        while (i < len && (text[i] == ' ' || text[i] == '\t' || text[i] == '\n' || text[i] == '\r')) i++;
        if (i >= len) break;
        {
            size_t start = i;
            while (i < len && !(text[i] == ' ' || text[i] == '\t' || text[i] == '\n' || text[i] == '\r')) i++;
            if (count >= max) return -2;
            if (!parse_i16_token(text + start, i - start, &out[count])) return -1;
            count++;
        }
    }
    return count;
}

static int parse_coeff(const char *s, int16_t *out)
{
    size_t n = strlen(s);
    if (!parse_i16_token(s, n, out)) return 0;
    return 1;
}

int main(int argc, char **argv)
{
    size_t len = 0;
    char *text;

    if (argc < 2) {
        puts("ERR usage");
        return 2;
    }
    text = read_all(&len);
    if (text == NULL) {
        puts("ERR mem");
        return 3;
    }

    if (strcmp(argv[1], "fir") == 0) {
        int16_t taps[8];
        int ntaps = argc - 2, i;
        int16_t *in, *out;
        long n;

        if (ntaps < 1 || ntaps > 8) { free(text); puts("ERR usage"); return 2; }
        for (i = 0; i < ntaps; ++i) {
            if (!parse_coeff(argv[2 + i], &taps[i])) { free(text); puts("ERR input"); return 2; }
        }
        in = (int16_t *)malloc(sizeof(int16_t) * DSP_MAX_SAMPLES);
        out = (int16_t *)malloc(sizeof(int16_t) * DSP_MAX_SAMPLES);
        if (in == NULL || out == NULL) { free(text); free(in); free(out); puts("ERR mem"); return 3; }
        n = parse_samples(text, len, in, DSP_MAX_SAMPLES);
        if (n == -2) { free(text); free(in); free(out); puts("ERR input"); return 2; }
        if (n < 0) { free(text); free(in); free(out); puts("ERR input"); return 2; }
        dsp_fir(taps, ntaps, in, (size_t)n, out);
        for (i = 0; i < n; ++i) printf("%d\n", (int)out[i]);
        free(text); free(in); free(out);
        return 0;
    }

    if (strcmp(argv[1], "iir") == 0) {
        int16_t c[5];
        int i;
        int16_t *in, *out;
        long n;

        if (argc != 7) { free(text); puts("ERR usage"); return 2; }
        for (i = 0; i < 5; ++i) {
            if (!parse_coeff(argv[2 + i], &c[i])) { free(text); puts("ERR input"); return 2; }
        }
        in = (int16_t *)malloc(sizeof(int16_t) * DSP_MAX_SAMPLES);
        out = (int16_t *)malloc(sizeof(int16_t) * DSP_MAX_SAMPLES);
        if (in == NULL || out == NULL) { free(text); free(in); free(out); puts("ERR mem"); return 3; }
        n = parse_samples(text, len, in, DSP_MAX_SAMPLES);
        if (n < 0) { free(text); free(in); free(out); puts("ERR input"); return 2; }
        dsp_iir(c[0], c[1], c[2], c[3], c[4], in, (size_t)n, out);
        for (i = 0; i < n; ++i) printf("%d\n", (int)out[i]);
        free(text); free(in); free(out);
        return 0;
    }

    if (strcmp(argv[1], "fft") == 0) {
        long n = 0;
        char *ep = NULL;
        int16_t *in;
        int32_t *re, *im;
        int i;

        if (argc != 3) { free(text); puts("ERR usage"); return 2; }
        n = strtol(argv[2], &ep, 10);
        if (ep == argv[2] || *ep != '\0' || n < 2 || n > 1024 || (n & (n - 1)) != 0) {
            free(text); puts("ERR usage"); return 2;
        }
        in = (int16_t *)malloc(sizeof(int16_t) * (size_t)n);
        re = (int32_t *)malloc(sizeof(int32_t) * (size_t)n);
        im = (int32_t *)malloc(sizeof(int32_t) * (size_t)n);
        if (in == NULL || re == NULL || im == NULL) {
            free(text); free(in); free(re); free(im); puts("ERR mem"); return 3;
        }
        {
            long got = parse_samples(text, len, in, n);
            if (got < 0 || got != n) {
                free(text); free(in); free(re); free(im);
                puts("ERR input");
                return 2;
            }
        }
        dsp_fft((int)n, in, re, im);
        for (i = 0; i < n; ++i) printf("%d %d\n", (int)re[i], (int)im[i]);
        free(text); free(in); free(re); free(im);
        return 0;
    }

    free(text);
    puts("ERR usage");
    return 2;
}
