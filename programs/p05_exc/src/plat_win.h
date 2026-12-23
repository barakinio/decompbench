#ifndef EXC_PLAT_WIN_H
#define EXC_PLAT_WIN_H

/* Peek a byte from the built-in 64-entry table.
 * idx < 64 -> returns 1 and stores (idx*37 + 11) & 0x3F.
 * idx >= 64 -> deliberately faults; the SEH guard catches it and returns 0. */
int plat_peek(unsigned idx, unsigned char *out);

#endif
