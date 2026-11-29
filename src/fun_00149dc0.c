#include "symbols.h"

/* bullet_cmdSetFlag8cBit10 0x149DC0, 48 bytes */
/* desc: Sets or clears bit 0x10 of the object's byte at +0x8C according to the first argument. */
int bullet_cmdSetFlag8cBit10(int a, unsigned char *p)
{
    if (a != 0) {
        p[0x8c] |= 0x10;
    } else {
        p[0x8c] &= 0xef;
    }
    return 1;
}
