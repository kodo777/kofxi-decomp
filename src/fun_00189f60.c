#include "symbols.h"

extern unsigned char FUN_00189e50(void);

/* FUN_00189f60 0x189F60, 80 bytes */
int FUN_00189f60(void)
{
    return g_sides[FUN_00189e50()].w64[0];
}
