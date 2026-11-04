#include "symbols.h"

extern unsigned char sides_getB06Mask(void);

/* FUN_0018a160 0x18A160, 96 bytes */
unsigned char FUN_0018a160(void)
{
    int i = 0;
    if (sides_getB06Mask() & 2) {
        i = 1;
    }
    return g_sides[i].b04;
}
