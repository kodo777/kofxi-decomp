#include "symbols.h"

/* result_getSideClearVariant 0x18A160, 96 bytes */
/* desc: Returns byte b04 of side 1 if its bit is set in the side b06 mask, else of side 0, for use as the clear-demo variant. */
unsigned char result_getSideClearVariant(void)
{
    int i = 0;
    if (sides_getB06Mask() & 2) {
        i = 1;
    }
    return g_sides[i].b04;
}
