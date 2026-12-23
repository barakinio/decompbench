#include "core.h"

#include <string.h>

/* ------------------------------------------------------------------ */
/* Block cipher                                                        */
/* ------------------------------------------------------------------ */

static uint32_t rotl32(uint32_t x, unsigned n)
{
    return (x << n) | (x >> (32u - n));
}

static uint64_t splitmix_next(uint64_t *state)
{
    uint64_t z = (*state += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
}

static void crypt_round_keys(uint64_t key, uint32_t rk[16])
{
    uint64_t s = key;
    int i;
    for (i = 0; i < 16; ++i) {
        rk[i] = (uint32_t)(splitmix_next(&s) >> 32);
    }
}

static uint32_t crypt_f(uint32_t r, uint32_t k)
{
    uint32_t x = r ^ k;
    x ^= rotl32(x, 7);
    x *= 0x85EBCA6Bu;
    x ^= x >> 13;
    x *= 0xC2B2AE35u;
    x ^= x >> 16;
    return x;
}

uint64_t crypt_block_encrypt(uint64_t key, uint64_t in)
{
    uint32_t rk[16];
    uint32_t l = (uint32_t)(in >> 32);
    uint32_t r = (uint32_t)in;
    int i;

    crypt_round_keys(key, rk);
    for (i = 0; i < 16; ++i) {
        uint32_t t = r;
        r = l ^ crypt_f(r, rk[i]);
        l = t;
    }
    return ((uint64_t)l << 32) | (uint64_t)r;
}

uint64_t crypt_block_decrypt(uint64_t key, uint64_t in)
{
    uint32_t rk[16];
    uint32_t l = (uint32_t)(in >> 32);
    uint32_t r = (uint32_t)in;
    int i;

    crypt_round_keys(key, rk);
    for (i = 15; i >= 0; --i) {
        uint32_t nl = r ^ crypt_f(l, rk[i]);
        uint32_t nr = l;
        l = nl;
        r = nr;
    }
    return ((uint64_t)l << 32) | (uint64_t)r;
}

/* ------------------------------------------------------------------ */
/* Arithmetic modulo M = 2^127 - 1, limb-based (no __int128)           */
/* ------------------------------------------------------------------ */

#define CRYPT_M_LIMBS 0xFFFFFFFFu

static void u128_zero(crypt_u128 *r)
{
    r->w[0] = r->w[1] = r->w[2] = r->w[3] = 0;
}

static int u128_is_zero(const crypt_u128 *a)
{
    return (a->w[0] | a->w[1] | a->w[2] | a->w[3]) == 0;
}

static int u128_is_m(const crypt_u128 *a)
{
    return a->w[0] == CRYPT_M_LIMBS && a->w[1] == CRYPT_M_LIMBS
        && a->w[2] == CRYPT_M_LIMBS && a->w[3] == 0x7FFFFFFFu;
}

static void u128_add(crypt_u128 *r, const crypt_u128 *a, const crypt_u128 *b)
{
    crypt_u128 t;
    uint64_t x;
    uint32_t carry = 0;
    unsigned i;

    for (i = 0; i < 4; ++i) {
        x = (uint64_t)a->w[i] + (uint64_t)b->w[i] + carry;
        t.w[i] = (uint32_t)x;
        carry = (uint32_t)(x >> 32);
    }

    for (;;) {
        uint32_t hi = t.w[3] >> 31;
        if (hi == 0) {
            break;
        }
        t.w[3] &= 0x7FFFFFFFu;
        x = (uint64_t)t.w[0] + hi;
        t.w[0] = (uint32_t)x;
        carry = (uint32_t)(x >> 32);
        for (i = 1; i < 4 && carry != 0; ++i) {
            x = (uint64_t)t.w[i] + carry;
            t.w[i] = (uint32_t)x;
            carry = (uint32_t)(x >> 32);
        }
    }

    if (u128_is_m(&t)) {
        u128_zero(&t);
    }
    *r = t;
}

static void bits_extract(const uint32_t *p, unsigned start, unsigned n, crypt_u128 *r)
{
    unsigned k;
    u128_zero(r);
    for (k = 0; k < n; ++k) {
        unsigned pos = start + k;
        uint32_t bit = (p[pos >> 5] >> (pos & 31u)) & 1u;
        r->w[k >> 5] |= bit << (k & 31u);
    }
}

static void u128_mul(crypt_u128 *r, const crypt_u128 *a, const crypt_u128 *b)
{
    uint32_t p[8];
    unsigned i, j;

    for (i = 0; i < 8; ++i) {
        p[i] = 0;
    }
    for (i = 0; i < 4; ++i) {
        uint32_t carry = 0;
        for (j = 0; j < 4; ++j) {
            uint64_t x = (uint64_t)p[i + j] + (uint64_t)a->w[i] * (uint64_t)b->w[j] + carry;
            p[i + j] = (uint32_t)x;
            carry = (uint32_t)(x >> 32);
        }
        {
            unsigned k = i + 4;
            uint64_t c = carry;
            while (c != 0 && k < 8) {
                uint64_t y = (uint64_t)p[k] + c;
                p[k] = (uint32_t)y;
                c = y >> 32;
                k++;
            }
        }
    }

    {
        crypt_u128 lo, hi, top, acc, tmp;
        bits_extract(p, 0, 127, &lo);
        bits_extract(p, 127, 127, &hi);
        bits_extract(p, 254, 2, &top);
        u128_add(&acc, &lo, &hi);
        if (!u128_is_zero(&top)) {
            u128_add(&tmp, &acc, &top);
            u128_add(&acc, &tmp, &top);
        }
        *r = acc;
    }
}

void crypt_powmod(const crypt_u128 *base, const crypt_u128 *exp, crypt_u128 *out)
{
    crypt_u128 r, b;
    int i;

    u128_zero(&r);
    r.w[0] = 1;
    b = *base;
    for (i = 126; i >= 0; --i) {
        u128_mul(&r, &r, &r);
        if ((exp->w[(unsigned)i >> 5] >> ((unsigned)i & 31u)) & 1u) {
            u128_mul(&r, &r, &b);
        }
    }
    *out = r;
}

static int hexval(int c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

int crypt_u128_from_hex(const char *hex, crypt_u128 *out)
{
    size_t n = strlen(hex), i;
    unsigned j;

    if (n == 0 || n > 32) {
        return 0;
    }
    u128_zero(out);
    for (i = 0; i < n; ++i) {
        int hv = hexval((unsigned char)hex[i]);
        uint32_t carry;
        if (hv < 0) {
            return 0;
        }
        carry = (uint32_t)hv;
        for (j = 0; j < 4; ++j) {
            uint32_t nw = (out->w[j] << 4) | carry;
            carry = out->w[j] >> 28;
            out->w[j] = nw;
        }
        if (carry != 0) {
            return 0;
        }
    }
    if ((out->w[3] >> 31) != 0) {
        return 0; /* >= 2^127 */
    }
    return 1;
}

void crypt_u128_to_hex(const crypt_u128 *v, char *out)
{
    static const char digits[] = "0123456789abcdef";
    int i, pos = 0, started = 0;

    for (i = 31; i >= 0; --i) {
        unsigned nib = (v->w[(unsigned)i >> 3] >> (((unsigned)i & 7u) * 4u)) & 0xFu;
        if (nib != 0 || started || i == 0) {
            out[pos++] = digits[nib];
            started = 1;
        }
    }
    out[pos] = '\0';
}
