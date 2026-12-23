#ifndef WIRE_CORE_H
#define WIRE_CORE_H

#include <stddef.h>
#include <stdint.h>

#define WIRE_MAX_PAYLOAD 65536u
#define WIRE_MAX_TYPES   6u          /* valid types: 0..5 */

enum {
    WIRE_OK      = 0,
    WIRE_E_HDR   = 1,
    WIRE_E_TYPE  = 2,
    WIRE_E_TRUNC = 3,
    WIRE_E_CRC   = 4,
    WIRE_E_LEN   = 5
};

/* Header byte layout:
 *   bits 0..2  type
 *   bit  3     urgent
 *   bit  4     ack
 *   bit  5     ext  (must equal (payload_len >= 256))
 *   bits 6..7  reserved (must be 0)
 * flags value returned by decode: urgent | ack<<1 | ext<<2
 */

size_t   wire_encode(uint8_t type, uint8_t urgent, uint8_t ack,
                     const uint8_t *payload, size_t len, uint8_t *out);
int      wire_decode(const uint8_t *buf, size_t len, size_t *consumed,
                     uint8_t *type, uint8_t *flags,
                     uint8_t *payload, size_t *plen);
uint16_t wire_crc16(const uint8_t *data, size_t len);
size_t   wire_varint_put(uint64_t v, uint8_t *out);
size_t   wire_varint_get(const uint8_t *buf, size_t len, uint64_t *out);

#endif
