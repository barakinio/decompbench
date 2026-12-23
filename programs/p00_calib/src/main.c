#include "core.h"

#include <inttypes.h>
#include <stdio.h>
#include <string.h>

static int hex_nibble(int c)
{
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    return -1;
}

int main(int argc, char **argv)
{
    const char *hex;
    size_t n, m, i, used;
    uint8_t buf[20];
    uint64_t val = 0;

    if (argc != 2) {
        puts("ERR usage");
        return 2;
    }
    hex = argv[1];
    n = strlen(hex);
    if (n == 0 || (n % 2) != 0 || n > 2 * sizeof(buf)) {
        puts("ERR hex");
        return 2;
    }
    m = n / 2;
    for (i = 0; i < m; ++i) {
        int hi = hex_nibble((unsigned char)hex[2 * i]);
        int lo = hex_nibble((unsigned char)hex[2 * i + 1]);
        if (hi < 0 || lo < 0) {
            puts("ERR hex");
            return 2;
        }
        buf[i] = (uint8_t)((hi << 4) | lo);
    }

    used = calib_varint_decode(buf, m, &val);
    if (used == 0) {
        puts("ERR varint");
        return 3;
    }

    printf("%" PRIu64 " %016" PRIx64 "\n", val, calib_hash(buf, m));
    return 0;
}
