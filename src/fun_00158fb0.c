#include "symbols.h"

extern int side_getOpponentIndex(int);

/* fx_opSetOwnerFlags10ClearOppSlot 0x158FB0, 128 bytes */
/* desc: Sets bit 0x10 in the owner's four bytes 0x319 to 0x337 (like fx_opSetOwnerFlags8) and clears the opponent side's held
 * effect slot g_sideWork[].i00, then returns 0. */
int fx_opSetOwnerFlags10ClearOppSlot(int a0, char *a1)
{
    if (a1) {
        unsigned char *p = *(unsigned char **)(a1 + 16);
        p[793] |= 0x10;
        p[803] |= 0x10;
        p[813] |= 0x10;
        p[823] |= 0x10;
        g_sideWork[side_getOpponentIndex((*(unsigned *)(p + 220) & 0xc) >> 2) & 0xff].i00 = 0;
    }
    return 0;
}
