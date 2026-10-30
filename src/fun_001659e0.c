#include "symbols.h"

/* FUN_001659e0 0x1659E0, 64 bytes */
int FUN_001659e0(int idx)
{
    int sh = (idx & 0xf) * 2;
    unsigned int *p = &g_9b47e0[idx >> 4];
    unsigned int v = *p | (2 << sh);

    *p = v;
    return (v >> sh) & 3;
}
