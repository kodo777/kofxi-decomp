#include "symbols.h"


/* FUN_00307040 0x307040, 96 bytes */
int FUN_00307040(int side)
{
    int c =g_sides[side].member[g_sides[side].b03].m01;
    if (g_settings.opt0 == 1) {
        c += 0x30;
    }
    return c;
}
