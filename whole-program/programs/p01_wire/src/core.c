#include "core.h"

#include <string.h>

#define WIRE_CRC_POLY 0x8BB7u

size_t wire_varint_put(uint64_t v, uint8_t *out)
{
    size_t n = 0;
    do {
        uint8_t b = (uint8_t)(v & 0x7Fu);
        v >>= 7;
        if (v != 0) {
            b |= 0x80u;
        }
        out[n++] = b;
    } while (v != 0);
    return n;
}

size_t wire_varint_get(const uint8_t *buf, size_t len, uint64_t *out)
{
    uint64_t v = 0;
    unsigned shift = 0;
    size_t i;

    for (i = 0; i < len && i < 5; ++i) {
        uint8_t b = buf[i];
        v |= (uint64_t)(b & 0x7Fu) << shift;
        if ((b & 0x80u) == 0) {
            if (i > 0 && b == 0) {
                return 0; /* non-canonical */
            }
            *out = v;
            return i + 1;
        }
        shift += 7;
    }
    return 0;
}

uint16_t wire_crc16(const uint8_t *data, size_t len)
{
    uint16_t crc = 0xFFFFu;
    size_t i;

    for (i = 0; i < len; ++i) {
        int bit;
        crc ^= (uint16_t)((uint16_t)data[i] << 8);
        for (bit = 0; bit < 8; ++bit) {
            if (crc & 0x8000u) {
                crc = (uint16_t)((crc << 1) ^ WIRE_CRC_POLY);
            } else {
                crc = (uint16_t)(crc << 1);
            }
        }
    }
    return crc;
}

size_t wire_encode(uint8_t type, uint8_t urgent, uint8_t ack,
                   const uint8_t *payload, size_t len, uint8_t *out)
{
    uint8_t hdr;
    size_t pos, vlen;
    uint16_t crc;

    if (type >= WIRE_MAX_TYPES || urgent > 1u || ack > 1u || len > WIRE_MAX_PAYLOAD) {
        return 0;
    }

    hdr = (uint8_t)((type & 7u)
                    | ((urgent & 1u) << 3)
                    | ((ack & 1u) << 4)
                    | ((len >= 256u) ? 0x20u : 0u));
    out[0] = hdr;

    pos = 1;
    vlen = wire_varint_put((uint64_t)len, out + pos);
    pos += vlen;

    if (len != 0) {
        memcpy(out + pos, payload, len);
        pos += len;
    }

    crc = wire_crc16(out, pos);
    out[pos++] = (uint8_t)(crc & 0xFFu);
    out[pos++] = (uint8_t)(crc >> 8);
    return pos;
}

int wire_decode(const uint8_t *buf, size_t len, size_t *consumed,
                uint8_t *type, uint8_t *flags,
                uint8_t *payload, size_t *plen)
{
    uint8_t hdr;
    uint64_t vlen64 = 0;
    size_t vlen, pos, body;
    uint16_t want, got;
    unsigned t, u, a, e;

    if (len < 1) {
        return WIRE_E_TRUNC;
    }
    hdr = buf[0];
    if ((hdr & 0xC0u) != 0) {
        return WIRE_E_HDR; /* reserved bits set */
    }
    t = (unsigned)(hdr & 7u);
    if (t >= WIRE_MAX_TYPES) {
        return WIRE_E_TYPE;
    }
    u = (unsigned)((hdr >> 3) & 1u);
    a = (unsigned)((hdr >> 4) & 1u);
    e = (unsigned)((hdr >> 5) & 1u);

    if (len < 2) {
        return WIRE_E_TRUNC;
    }
    vlen = wire_varint_get(buf + 1, len - 1, &vlen64);
    if (vlen == 0) {
        return WIRE_E_HDR;
    }
    if (vlen64 > WIRE_MAX_PAYLOAD) {
        return WIRE_E_LEN;
    }
    if (((vlen64 >= 256u) ? 1u : 0u) != e) {
        return WIRE_E_HDR; /* ext flag disagrees with length */
    }
    pos = 1 + vlen;
    body = (size_t)vlen64;
    if (len - pos < body || len - pos - body < 2) {
        return WIRE_E_TRUNC;
    }
    want = wire_crc16(buf, pos + body);
    got = (uint16_t)((uint16_t)buf[pos + body]
                     | ((uint16_t)buf[pos + body + 1] << 8));
    if (want != got) {
        return WIRE_E_CRC;
    }
    if (body != 0) {
        memcpy(payload, buf + pos, body);
    }
    *type = (uint8_t)t;
    *flags = (uint8_t)(u | (a << 1) | (e << 2));
    *plen = body;
    *consumed = pos + body + 2;
    return WIRE_OK;
}
