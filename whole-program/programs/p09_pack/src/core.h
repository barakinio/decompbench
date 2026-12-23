#ifndef PACK_CORE_H
#define PACK_CORE_H

#include <stddef.h>
#include <stdint.h>

#define PACK_MAX_RAW    (1u << 24)
#define PACK_HEADER_LEN 268u
#define PACK_WINDOW     4096u
#define PACK_MIN_MATCH  3u
#define PACK_MAX_MATCH  18u
#define PACK_MAX_BITS   15

enum {
    PACK_OK      = 0,
    PACK_E_MAGIC = 1,
    PACK_E_TRUNC = 2,
    PACK_E_LEN   = 3,
    PACK_E_CODE  = 4,
    PACK_E_MEM   = 5
};

/* Compress raw[0..n) into a malloc'd buffer. Caller frees *out.
 * Returns PACK_OK or a PACK_E_* code. */
int pack_compress(const uint8_t *raw, size_t n, uint8_t **out, size_t *out_len);

/* Decompress src[0..n) into a malloc'd buffer. Caller frees *out. */
int pack_decompress(const uint8_t *src, size_t n, uint8_t **out, size_t *out_len);

#endif
