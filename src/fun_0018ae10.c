#include "symbols.h"

/* side_setH12 0x18AE10, 64 bytes */
int side_setH12(unsigned int a, short v)
{
    g_sides[(a & 0xc) >> 2].h12 = v;
    return 0;
}
