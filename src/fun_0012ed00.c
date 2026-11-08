#include "symbols.h"

/* FUN_0012ed00 0x12ED00, 208 bytes */
int FUN_0012ed00(unsigned char *p, int k)
{
    switch ((unsigned char)k) {
    case 0:
    case 3:
        break;
    case 1:
    case 2:
        if (g_sides[0].member[0].charaId == p[4]) return;
        break;
    case 4:
    case 5:
        if (g_sides[1].member[0].charaId == p[4]) return;
        break;
    }
    g_411d10 = FUN_0032c8b0(5, g_35c2f0[p[4]]);
    FUN_0012e9c0(g_411d10, k, p[4], p[5], p[6]);
    return 1;
}
