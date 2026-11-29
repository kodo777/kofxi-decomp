#include "symbols.h"

/* side_getExtraTaskByIndex 0x1635F0, 64 bytes */
/* desc: returns the side's word at +0xa8 by raw index */
int side_getExtraTaskByIndex(unsigned a, unsigned char b)
{
    return g_sides[(a & 0xC) >> 2].wa8[b];
}
