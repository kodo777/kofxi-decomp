#include "symbols.h"

/* FUN_001a0400 0x1A0400, 48 bytes */
void FUN_001a0400(int slot)
{
    unsigned char *p = g_9bdb50 + slot * 0x248;
    p[10] = 0;
    FUN_0019ffc0(slot);
}
