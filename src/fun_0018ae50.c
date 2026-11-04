#include "symbols.h"

extern unsigned char FUN_00189e50(void);

/* FUN_0018ae50 0x18AE50, 80 bytes */
unsigned short FUN_0018ae50(void)
{
    return g_sides[FUN_00189e50()].h12;
}
