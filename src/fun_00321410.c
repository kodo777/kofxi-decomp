#include "symbols.h"

extern void file_loadCharResNow(int);

/* scene_GamePlayLoadMemberNow 0x321410, 128 bytes */
/* desc: Loads one team member's sprite data, palettes and extra characters in one call. */
int scene_GamePlayLoadMemberNow(unsigned char *p, int a)
{
    int id;
    if (p[1] == 0xFF) {
        p[1] = 0;
    }
    id = p[1];
    file_loadCharResNow(id);
    gfx_tryLoadCharaPalettes_2(p, a & 0xFF);
    actor_loadPartnerChara(id, 0);
    actor_loadPartnerChara(id, 1);
    return 0;
}
