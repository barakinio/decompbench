#include "core.h"

#include <stdlib.h>
#include <string.h>

#define PACK_MAGIC0 'D'
#define PACK_MAGIC1 'B'
#define PACK_MAGIC2 'H'
#define PACK_MAGIC3 '1'

typedef struct {
    uint64_t freq;
    int left, right, parent;
} huff_node;

typedef struct {
    uint8_t *buf;
    size_t cap;
    size_t pos;
    unsigned bitcnt;
} bit_writer;

typedef struct {
    const uint8_t *buf;
    size_t len;
    size_t pos;
    unsigned bit;
} bit_reader;

static uint32_t get_le32(const uint8_t *p)
{
    return (uint32_t)p[0]
         | ((uint32_t)p[1] << 8)
         | ((uint32_t)p[2] << 16)
         | ((uint32_t)p[3] << 24);
}

static void put_le32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v & 0xFFu);
    p[1] = (uint8_t)((v >> 8) & 0xFFu);
    p[2] = (uint8_t)((v >> 16) & 0xFFu);
    p[3] = (uint8_t)((v >> 24) & 0xFFu);
}

/* ------------------------------------------------------------------ */
/* LZ77: greedy, window 4096, match 3..18, nearest offset wins ties   */
/* ------------------------------------------------------------------ */

static size_t lz_compress(const uint8_t *src, size_t n, uint8_t *dst, size_t cap)
{
    size_t i = 0, dp = 0;
    size_t flag_pos = 0;
    unsigned flag = 0;
    unsigned nflag = 0;

    while (i < n) {
        size_t best_len = 0, best_off = 0;
        size_t max_off = (i < PACK_WINDOW) ? i : PACK_WINDOW;
        size_t max_len = n - i;
        if (max_len > PACK_MAX_MATCH) {
            max_len = PACK_MAX_MATCH;
        }
        if (max_len >= PACK_MIN_MATCH) {
            size_t off;
            for (off = 1; off <= max_off; ++off) {
                size_t l = 0;
                while (l < max_len && src[i - off + l] == src[i + l]) {
                    l++;
                }
                if (l > best_len) {
                    best_len = l;
                    best_off = off;
                    if (l == max_len) {
                        break;
                    }
                }
            }
        }

        if (best_len >= PACK_MIN_MATCH) {
            uint32_t o = (uint32_t)(best_off - 1);
            uint32_t b0 = o & 0xFFu;
            uint32_t b1 = ((o >> 8) & 0x0Fu)
                        | ((((uint32_t)best_len - 3u) & 0x0Fu) << 4);
            if (nflag == 0) {
                if (dp >= cap) return 0;
                flag_pos = dp++;
                flag = 0;
            }
            if (dp + 2 > cap) return 0;
            dst[dp++] = (uint8_t)b0;
            dst[dp++] = (uint8_t)b1;
            i += best_len;
        } else {
            if (nflag == 0) {
                if (dp >= cap) return 0;
                flag_pos = dp++;
                flag = 0;
            }
            flag |= 0x80u >> nflag;
            if (dp >= cap) return 0;
            dst[dp++] = src[i++];
        }
        nflag++;
        if (nflag == 8u) {
            dst[flag_pos] = (uint8_t)flag;
            nflag = 0;
        }
    }
    if (nflag != 0) {
        dst[flag_pos] = (uint8_t)flag;
    }
    return dp;
}

/* ------------------------------------------------------------------ */
/* Huffman code lengths (max 15; fallback: flat 8 bits for used syms) */
/* ------------------------------------------------------------------ */

static void huff_lengths(const uint8_t *data, size_t n, uint8_t lens[256])
{
    uint64_t freq[256];
    huff_node nodes[512];
    int leaf[256];
    int nn = 0, nroots = 0, used = 0;
    int s, i, maxlen = 0;

    memset(lens, 0, 256);
    memset(freq, 0, sizeof(freq));
    for (i = 0; i < (int)n; ++i) {
        freq[data[i]]++;
    }
    for (s = 0; s < 256; ++s) {
        if (freq[s] != 0) {
            used++;
        }
    }
    if (used == 0) {
        return;
    }
    if (used == 1) {
        for (s = 0; s < 256; ++s) {
            if (freq[s] != 0) {
                lens[s] = 1;
                return;
            }
        }
        return;
    }

    for (s = 0; s < 256; ++s) {
        if (freq[s] != 0) {
            nodes[nn].freq = freq[s];
            nodes[nn].left = -1;
            nodes[nn].right = -1;
            nodes[nn].parent = -1;
            leaf[s] = nn;
            nn++;
            nroots++;
        }
    }

    while (nroots > 1) {
        int a = -1, b = -1;
        for (i = 0; i < nn; ++i) {
            if (nodes[i].parent != -1) {
                continue;
            }
            if (a < 0 || nodes[i].freq < nodes[a].freq) {
                b = a;
                a = i;
            } else if (b < 0 || nodes[i].freq < nodes[b].freq) {
                b = i;
            }
        }
        nodes[nn].freq = nodes[a].freq + nodes[b].freq;
        nodes[nn].left = a;
        nodes[nn].right = b;
        nodes[nn].parent = -1;
        nodes[a].parent = nn;
        nodes[b].parent = nn;
        nn++;
        nroots--;
    }

    for (s = 0; s < 256; ++s) {
        if (freq[s] != 0) {
            int d = 0, x = leaf[s];
            while (nodes[x].parent != -1) {
                d++;
                x = nodes[x].parent;
            }
            lens[s] = (uint8_t)d;
            if (d > maxlen) {
                maxlen = d;
            }
        }
    }
    if (maxlen > PACK_MAX_BITS) {
        for (s = 0; s < 256; ++s) {
            if (freq[s] != 0) {
                lens[s] = 8;
            }
        }
    }
}

static void canon_codes(const uint8_t lens[256], uint32_t codes[256])
{
    int bl_count[16];
    uint32_t next_code[16];
    uint32_t c = 0;
    int bits, s;

    memset(bl_count, 0, sizeof(bl_count));
    memset(next_code, 0, sizeof(next_code));
    for (s = 0; s < 256; ++s) {
        if (lens[s] != 0) {
            bl_count[lens[s]]++;
        }
    }
    for (bits = 1; bits <= PACK_MAX_BITS; ++bits) {
        c = (c + (uint32_t)bl_count[bits - 1]) << 1;
        next_code[bits] = c;
    }
    for (s = 0; s < 256; ++s) {
        if (lens[s] != 0) {
            codes[s] = next_code[lens[s]]++;
        } else {
            codes[s] = 0;
        }
    }
}

static void bw_put_bit(bit_writer *b, unsigned bit)
{
    if (b->bitcnt == 0) {
        b->buf[b->pos] = 0;
    }
    if (bit != 0) {
        b->buf[b->pos] |= (uint8_t)(0x80u >> b->bitcnt);
    }
    b->bitcnt++;
    if (b->bitcnt == 8u) {
        b->bitcnt = 0;
        b->pos++;
    }
}

static void bw_put_code(bit_writer *b, uint32_t code, int len)
{
    int i;
    for (i = len - 1; i >= 0; --i) {
        bw_put_bit(b, (code >> i) & 1u);
    }
}

static int br_get_bit(bit_reader *b, unsigned *out)
{
    if (b->pos >= b->len) {
        return 0;
    }
    *out = (unsigned)((b->buf[b->pos] >> (7u - b->bit)) & 1u);
    b->bit++;
    if (b->bit == 8u) {
        b->bit = 0;
        b->pos++;
    }
    return 1;
}

/* ------------------------------------------------------------------ */
/* Public API                                                          */
/* ------------------------------------------------------------------ */

int pack_compress(const uint8_t *raw, size_t n, uint8_t **out, size_t *out_len)
{
    uint8_t *lz, *res;
    uint8_t lens[256];
    uint32_t codes[256];
    size_t lz_cap, lz_len, out_cap, payload_len, total;
    size_t i;

    if (n > PACK_MAX_RAW) {
        return PACK_E_LEN;
    }
    lz_cap = n + (n + 7) / 8 + 8;
    lz = (uint8_t *)malloc(lz_cap);
    if (lz == NULL) {
        return PACK_E_MEM;
    }
    lz_len = lz_compress(raw, n, lz, lz_cap);
    huff_lengths(lz, lz_len, lens);

    out_cap = PACK_HEADER_LEN + (lz_len == 0 ? 0 : lz_len * 2 + 2);
    res = (uint8_t *)malloc(out_cap);
    if (res == NULL) {
        free(lz);
        return PACK_E_MEM;
    }

    res[0] = PACK_MAGIC0;
    res[1] = PACK_MAGIC1;
    res[2] = PACK_MAGIC2;
    res[3] = PACK_MAGIC3;
    put_le32(res + 4, (uint32_t)n);
    put_le32(res + 8, (uint32_t)lz_len);
    memcpy(res + 12, lens, 256);

    payload_len = 0;
    if (lz_len != 0) {
        bit_writer bw;
        canon_codes(lens, codes);
        bw.buf = res + PACK_HEADER_LEN;
        bw.cap = out_cap - PACK_HEADER_LEN;
        bw.pos = 0;
        bw.bitcnt = 0;
        for (i = 0; i < lz_len; ++i) {
            uint8_t sym = lz[i];
            bw_put_code(&bw, codes[sym], (int)lens[sym]);
        }
        payload_len = bw.pos + (bw.bitcnt != 0 ? 1 : 0);
    }
    total = PACK_HEADER_LEN + payload_len;
    free(lz);
    *out = res;
    *out_len = total;
    return PACK_OK;
}

int pack_decompress(const uint8_t *src, size_t n, uint8_t **out, size_t *out_len)
{
    uint32_t orig, lz_len;
    const uint8_t *lens, *payload;
    size_t payload_len;
    int bl_count[16], first_code[16], first_sym[16];
    uint8_t syms[256];
    uint8_t *lz = NULL, *dst = NULL;
    int nz = 0, single_len = 0, s;

    *out = NULL;
    *out_len = 0;

    if (n < 4) {
        return PACK_E_TRUNC;
    }
    if (src[0] != PACK_MAGIC0 || src[1] != PACK_MAGIC1
        || src[2] != PACK_MAGIC2 || src[3] != PACK_MAGIC3) {
        return PACK_E_MAGIC;
    }
    if (n < PACK_HEADER_LEN) {
        return PACK_E_TRUNC;
    }
    orig = get_le32(src + 4);
    lz_len = get_le32(src + 8);
    if (orig > PACK_MAX_RAW) {
        return PACK_E_LEN;
    }
    {
        uint64_t max_lz = 2ull * (uint64_t)orig + ((uint64_t)orig + 7ull) / 8ull;
        if ((uint64_t)lz_len > max_lz) {
            return PACK_E_LEN;
        }
    }

    lens = src + 12;
    payload = src + PACK_HEADER_LEN;
    payload_len = n - PACK_HEADER_LEN;

    memset(bl_count, 0, sizeof(bl_count));
    memset(first_code, 0, sizeof(first_code));
    memset(first_sym, 0, sizeof(first_sym));

    for (s = 0; s < 256; ++s) {
        int l = (int)lens[s];
        if (l > PACK_MAX_BITS) {
            return PACK_E_CODE;
        }
        if (l > 0) {
            bl_count[l]++;
            nz++;
            single_len = l;
        }
    }

    if (nz == 0) {
        if (lz_len != 0) {
            return PACK_E_CODE;
        }
    } else {
        int kraft = 0, bits;
        if (lz_len == 0) {
            return PACK_E_CODE;
        }
        if (nz == 1) {
            if (single_len != 1) {
                return PACK_E_CODE;
            }
        } else {
            for (bits = 1; bits <= PACK_MAX_BITS; ++bits) {
                kraft += bl_count[bits] * (1 << (PACK_MAX_BITS - bits));
            }
            if (kraft > 32768) {
                return PACK_E_CODE;
            }
        }
        {
            int c = 0, ns = 0;
            for (bits = 1; bits <= PACK_MAX_BITS; ++bits) {
                c = (c + bl_count[bits - 1]) << 1;
                first_code[bits] = c;
                first_sym[bits] = ns;
                for (s = 0; s < 256; ++s) {
                    if ((int)lens[s] == bits) {
                        syms[ns++] = (uint8_t)s;
                    }
                }
            }
        }
    }

    if (lz_len != 0) {
        bit_reader br;
        uint32_t k;

        lz = (uint8_t *)malloc(lz_len);
        if (lz == NULL) {
            return PACK_E_MEM;
        }
        br.buf = payload;
        br.len = payload_len;
        br.pos = 0;
        br.bit = 0;

        for (k = 0; k < lz_len; ++k) {
            int len, code = 0, sym = -1;
            for (len = 1; len <= PACK_MAX_BITS; ++len) {
                unsigned bit;
                if (!br_get_bit(&br, &bit)) {
                    free(lz);
                    return PACK_E_TRUNC;
                }
                code = (code << 1) | (int)bit;
                if (bl_count[len] > 0 && code >= first_code[len]
                    && code - first_code[len] < bl_count[len]) {
                    sym = (int)syms[first_sym[len] + (code - first_code[len])];
                    break;
                }
            }
            if (sym < 0) {
                free(lz);
                return PACK_E_CODE;
            }
            lz[k] = (uint8_t)sym;
        }
        {
            size_t consumed = br.pos + (br.bit != 0 ? 1 : 0);
            if (consumed != payload_len) {
                free(lz);
                return PACK_E_LEN;
            }
        }
    } else {
        if (payload_len != 0) {
            return PACK_E_LEN;
        }
    }

    if (orig != 0) {
        dst = (uint8_t *)malloc(orig);
        if (dst == NULL) {
            free(lz);
            return PACK_E_MEM;
        }
    }

    {
        uint32_t lp = 0, op = 0;
        int err = 0;
        while (lp < lz_len && !err) {
            uint8_t flag = lz[lp++];
            int j;
            for (j = 0; j < 8 && lp < lz_len; ++j) {
                if ((flag & (0x80u >> j)) != 0) {
                    if (op >= orig) {
                        err = 1;
                        break;
                    }
                    dst[op++] = lz[lp++];
                } else {
                    uint32_t b0, b1, off, len, k;
                    if (lp + 2 > lz_len) {
                        err = 1;
                        break;
                    }
                    b0 = lz[lp];
                    b1 = lz[lp + 1];
                    lp += 2;
                    off = (b0 | ((b1 & 0x0Fu) << 8)) + 1u;
                    len = ((b1 >> 4) & 0x0Fu) + 3u;
                    if (off > op || op + len > orig) {
                        err = 1;
                        break;
                    }
                    for (k = 0; k < len; ++k) {
                        dst[op] = dst[op - off];
                        op++;
                    }
                }
            }
            if (j == 0) {
                err = 1;
            }
        }
        if (err || lp != lz_len || op != orig) {
            free(lz);
            free(dst);
            return PACK_E_LEN;
        }
    }

    free(lz);
    *out = dst;
    *out_len = orig;
    return PACK_OK;
}
