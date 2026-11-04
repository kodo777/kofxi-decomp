#include "symbols.h"

extern unsigned char FUN_00189e50(void);

/* FUN_0018a0e0 0x18A0E0, 80 bytes */
unsigned char FUN_0018a0e0(void)
{
    return g_sides[FUN_00189e50()].b04;
}
