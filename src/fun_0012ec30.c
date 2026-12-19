#include "symbols.h"
#include "port.h"

/* gfx_tryLoadCharaPalettes 0x12EC30, 208 bytes */
/* desc: fetches the chara's palette file and calls the palette pair loader unless that side already has the chara */
/* port: the early returns (that side already has the chara) leave v0 as the caller set it; the only caller,
 * scene_GamePlayLoadMemberStep (0x321328), has just loaded g_3663c0 == -1 into v0, so the PS2 returns -1 (nonzero: the stage
 * counts as done) */
int gfx_tryLoadCharaPalettes(unsigned char *p, int kind)
{
    switch ((unsigned char)kind) {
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
    gfx_loadCharaPalettePair(g_411d10, kind, p[4], p[5], p[6]);
    return 1;
}
