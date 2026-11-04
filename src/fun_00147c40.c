#include "symbols.h"


/* FUN_00147c40 0x147C40, 64 bytes */
int FUN_00147c40(int a0, int a1)
{
    g_sides[(*(unsigned int *)(a1 + 0xdc) & 0xc) >> 2].h12 |= 2;
    return 0;
}
