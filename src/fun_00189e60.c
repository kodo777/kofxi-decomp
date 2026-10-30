#include "symbols.h"

/* FUN_00189e60 0x189E60, 48 bytes */
int FUN_00189e60(unsigned int a)
{
    return g_sides[(a & 0xc) >> 2].w64[1];
}
