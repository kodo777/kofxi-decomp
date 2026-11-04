#include "symbols.h"


/* side_isMemberFieldNonPositive 0x18B420, 64 bytes */
int side_isMemberFieldNonPositive(unsigned a)
{
    return g_sides[(a & 0xC) >> 2].h2e <= 0;
}
