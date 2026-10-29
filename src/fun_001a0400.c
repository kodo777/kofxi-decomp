#include "symbols.h"

/* FUN_001a0400 0x1A0400, 48 bytes */
void FUN_001a0400(int slot)
{
    Side *p = &g_sides[slot];
    p->b0a = 0;
    FUN_0019ffc0(slot);
}
