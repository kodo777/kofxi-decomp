#include "symbols.h"


/* bullet_cmdSetSideFlag12Bit2 0x147C40, 64 bytes */
/* desc: Script command that sets bit 2 of its side's flag halfword at +0x12. */
int bullet_cmdSetSideFlag12Bit2(int a0, int a1)
{
    g_sides[(*(unsigned int *)(a1 + 0xdc) & 0xc) >> 2].h12 |= 2;
    return 0;
}
