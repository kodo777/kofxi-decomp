#include "symbols.h"
extern int FUN_0014b730(int, int, int);

extern int file_loadCharResStep(int);
extern int gfx_tryLoadCharaPalettes(unsigned char *p, int kind);
extern int snd_pollMemberLoadStub(int, int, int);

/* scene_GamePlayLoadMemberStep 0x3212A0, 368 bytes */
/* desc: Staged loader for one team member's sprite data, palettes, extra characters and sound; returns 1 when done. */
int scene_GamePlayLoadMemberStep(unsigned char *p, int a1)
{
    unsigned short id;
    if (p[1] == 255) p[1] = 0;
    id = p[1];
    switch (g_1dc03d8) {
    case 0:
        if (file_loadCharResStep(id)) g_1dc03d8++;
        break;
    case 1:
        if (g_3663c0 == -1) {
            if (gfx_tryLoadCharaPalettes(p, a1)) g_1dc03d8++;
        }
        break;
    case 2:
        if (actor_loadPartnerCharaStep(id, 0)) g_1dc03d8++;
        break;
    case 3:
        if (actor_loadPartnerCharaStep(id, 1)) g_1dc03d8++;
        break;
    case 4:
        if (snd_pollMemberLoadStub(id, a1 & 0xff, p[16])) g_1dc03d8 = 5;
        break;
    case 5:
        if (FUN_0014b730(id, a1 & 0xff, p[16])) {
            g_1dc03d8 = 0;
            return 1;
        }
        break;
    }
    return 0;
}

