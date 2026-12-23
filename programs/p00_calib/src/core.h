#ifndef CALIB_CORE_H
#define CALIB_CORE_H

#include <stddef.h>
#include <stdint.h>

/* Decode a LEB128-style unsigned varint from buf[0..len).
 * Returns the number of bytes consumed, or 0 if the encoding is truncated,
 * overlong (non-canonical) or does not fit in 64 bits. */
size_t calib_varint_decode(const uint8_t *buf, size_t len, uint64_t *out);

/* 64-bit FNV-1a variant with a non-standard offset basis. */
uint64_t calib_hash(const uint8_t *buf, size_t len);

#endif
