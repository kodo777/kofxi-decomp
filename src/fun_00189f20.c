#include "symbols.h"


/* FUN_00189f20 0x189F20, 64 bytes */
int *FUN_00189f20(unsigned int a)
{
    return g_sides[(a & 0xc) >> 2].memberPtr[(a & 0x30) >> 4];
}
