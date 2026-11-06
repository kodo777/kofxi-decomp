#include "symbols.h"

/* FUN_00185f10 0x185F10, 160 bytes: rotates the side's member order bytes b28..b2a left by one, then member[order[j]].m10 = j.
 * The b28..b2a bytes are indexed as an array (&b28)[j]; the loops are the original's (CW unrolls them and keeps a separate
 * &b28 - 1 store base, which the straight-line version does not give). */
void FUN_00185f10(int i)
{
    int j;
    unsigned char t;

    t = g_sides[i].b28;
    for (j = 1; j < 3; j++) (&g_sides[i].b28)[j - 1] = (&g_sides[i].b28)[j];
    (&g_sides[i].b28)[2] = t;
    for (j = 0; j < 3; j++) g_sides[i].member[(&g_sides[i].b28)[j]].m10 = j;
}
