#include "core.h"

#define CALIB_HASH_BASIS 0x9E3779B97F4A7C15ULL
#define CALIB_HASH_PRIME 0x00000100000001B3ULL

size_t calib_varint_decode(const uint8_t *buf, size_t len, uint64_t *out)
{
    uint64_t value = 0;
    unsigned shift = 0;
    size_t i;

    for (i = 0; i < len && i < 10; ++i) {
        uint8_t b = buf[i];

        if (shift == 63 && (b & 0x7Fu) > 1u) {
            return 0; /* more than 64 bits of payload */
        }
        value |= (uint64_t)(b & 0x7Fu) << shift;

        if ((b & 0x80u) == 0) {
            if (i > 0 && b == 0) {
                return 0; /* non-canonical overlong encoding */
            }
            *out = value;
            return i + 1;
        }
        shift += 7;
    }
    return 0; /* truncated or too long */
}

uint64_t calib_hash(const uint8_t *buf, size_t len)
{
    uint64_t h = CALIB_HASH_BASIS;
    size_t i;

    for (i = 0; i < len; ++i) {
        h ^= (uint64_t)buf[i];
        h *= CALIB_HASH_PRIME;
    }
    return h;
}
