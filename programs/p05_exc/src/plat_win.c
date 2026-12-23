#include "plat_win.h"

#include <windows.h>

int plat_peek(unsigned idx, unsigned char *out)
{
    if (idx < 64u) {
        *out = (unsigned char)((idx * 37u + 11u) & 0x3Fu);
        return 1;
    }
    __try {
        volatile unsigned char *p = (volatile unsigned char *)(ULONG_PTR)0;
        *out = *p;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
    return 1;
}
