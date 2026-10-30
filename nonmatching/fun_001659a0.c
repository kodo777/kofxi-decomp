/* NON-MATCHING best attempt: 98.7%: only regalloc differs (target or->v0, srlv->v1; ours swapped). Tried reorder of store/return, |=, temps, mask first, unsigned arg (worse, srl vs sra) */
#include "symbols.h"

/* FUN_001659a0 0x1659A0, 64 bytes */
int FUN_001659a0(int idx)
{
    int sh = (idx & 0xf) * 2;
    unsigned int *p = &g_9b47e0[idx >> 4];
    unsigned int m = 1 << sh;
    unsigned int old = *p;
    unsigned int nw = old | m;
    *p = nw;
    return (old >> sh) & 3;
}
