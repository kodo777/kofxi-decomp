#include "symbols.h"

/* side_getExtraTaskByIndex 0x1635F0, 64 bytes */
int side_getExtraTaskByIndex(unsigned a, unsigned char b)
{
    return g_sides[(a & 0xC) >> 2].wa8[b];
}
