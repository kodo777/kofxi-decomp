#include "symbols.h"

extern unsigned char FUN_00189e50(void);

/* FUN_0018aea0 0x18AEA0, 80 bytes */
int FUN_0018aea0(int unused, unsigned short arg)
{
    g_sides[FUN_00189e50()].h12 = arg;
    return 0;
}
