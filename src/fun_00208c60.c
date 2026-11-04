#include "symbols.h"

extern void FUN_0014e3f0(int, int);

/* FUN_00208c60 0x208C60, 144 bytes */
unsigned char FUN_00208c60(unsigned char count, unsigned char cur, unsigned short flags)
{
    unsigned char prev = cur;

    if (flags & 0x80) {
        if (prev != 0) {
            cur--;
        }
    } else if (flags & 0x20) {
        if (prev != count - 1) {
            cur++;
        }
    }
    if (cur != prev) {
        FUN_0014e3f0(0x125, 0);
    }
    return cur;
}
