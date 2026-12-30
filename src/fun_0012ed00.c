#include "symbols.h"
#include "port.h"

/* gfx_tryLoadCharaPalettes_2 0x12ED00, 208 bytes */
/* desc: identical body to gfx_tryLoadCharaPalettes (0x12EC30): fetches the chara palette file and loads the palette pair unless
 * that side already has the chara; called by the one-shot member load scene_GamePlayLoadMemberNow, the original by the staged load scene_GamePlayLoadMemberStep */
/* port: the early returns leave v0 as the caller set it (file_loadCharResNow's result in the only caller,
 * scene_GamePlayLoadMemberNow, which discards the value); -1 as in gfx_tryLoadCharaPalettes */
int gfx_tryLoadCharaPalettes_2(unsigned char *p, int k)
{
    switch ((unsigned char)k) {
    case 0:
    case 3:
        break;
    case 1:
    case 2:
        if (g_sides[0].member[0].charaId == p[4]) return PORT_ONLY(-1);
        break;
    case 4:
    case 5:
        if (g_sides[1].member[0].charaId == p[4]) return PORT_ONLY(-1);
        break;
    }
    g_411d10 = file_getPackEntry(5, g_35c2f0[p[4]]);
    gfx_loadCharaPalettePair(g_411d10, k, p[4], p[5], p[6]);
    return 1;
}
