#include "symbols.h"

/* gfx_tryLoadCharaPalettes 0x12EC30, 208 bytes */
/* desc: fetches the chara's palette file and calls the palette pair loader unless that side already has the chara */
int gfx_tryLoadCharaPalettes(unsigned char *p, int kind)
{
    switch ((unsigned char)kind) {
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
    g_411d10 = file_getPackEntry(5, g_35c2f0[p[4]]);
    gfx_loadCharaPalettePair(g_411d10, kind, p[4], p[5], p[6]);
    return 1;
}
