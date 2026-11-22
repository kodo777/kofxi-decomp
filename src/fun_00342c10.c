#include "symbols.h"

extern void FUN_0014e3f0(int, int);

/* FUN_00342c10 0x342C10, 144 bytes */
unsigned char FUN_00342c10(unsigned char count, unsigned char cur, unsigned short flags)
{
    unsigned char old = cur;
    if (flags & 0x80) {
        cur = (old == 0) ? 0 : old - 1;
    } else if (flags & 0x20) {
        cur = (old == count - 1) ? count - 1 : old + 1;
    }
    if (cur != old) {
        FUN_0014e3f0(0x125, 0);
    }
    return cur;
}
