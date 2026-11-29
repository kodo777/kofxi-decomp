#include "symbols.h"

/* bullet_cmdSetFlag8cBit20 0x149D90, 48 bytes */
/* desc: Sets or clears bit 0x20 of the object's byte at +0x8C according to the first argument. */
int bullet_cmdSetFlag8cBit20(int a, unsigned char *p)
{
    if (a != 0) {
        p[0x8c] |= 0x20;
    } else {
        p[0x8c] &= 0xdf;
    }
    return 1;
}
