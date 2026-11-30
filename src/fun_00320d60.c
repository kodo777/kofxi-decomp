#include "symbols.h"

extern void director_resetBanks(void);
extern void file_resetLoadStatus(void);
extern void side_resetByMode(void);
extern void stage_loadData(void);
extern int scene_GamePlayLoadCharaAssetsAll(unsigned char *p);
extern short g_1dcf370;
extern unsigned char g_9bced0;
extern unsigned char g_1dc03e8;
extern int g_1dc0388;
extern unsigned char g_9bd9a0;
extern int g_1dc03a0[6];
extern void *g_1dc03c0[6];

/* scene_GamePlayLoadAll 0x320D60, 400 bytes */
/* desc: Performs the whole GamePlay load in one call, used while the Now Loading screen is shown. */
int scene_GamePlayLoadAll(void)
{
    int i, j, base;
    Side *s;

    director_resetBanks();
    director_resetSlots();
    actor_clearLinkedPairs();
    FUN_0017dba0();
    fx_resetScreenDimState_2();
    file_resetLoadStatus();
    charRes_resetAll();
    stage_selectForFight();
    scene_GamePlayResetLoadScreen();
    g_1dcf370 = 0;
    g_9bced0 = 0;
    g_1dc03e8 = 0;
    g_9bd9a0 = 0;
    g_1dc0388 = 1;
    slots_releaseAll();
    for (i = 0, base = 0, s = g_sides; i < 2; i++, base += 3, s = (Side *)((char *)s + 0x248)) {
        unsigned char *p;
        for (j = 0, p = (unsigned char *)s; j < 3; j++, p += 0x20) {
            int k = j + base;
            g_1dc03a0[k] = k;
            g_1dc03c0[k] = p + 0x14c;
            FUN_00311250(p[0x14d]);
        }
    }
    side_resetByMode();
    stage_loadData();
    snd_loadStageBankSync(g_stageId);
    snd_loadAllMemberBanks();
    scene_GamePlayLoadCommonPack();
    scene_GamePlayLoadPackImages();
    scene_GamePlayBindPackEntry5();
    gfx_loadCyclePalettes();
    scene_GamePlayBindPackEntries();
    scene_GamePlayLoadCharaAssetsAll(&g_1dc03e8);
    g_1dc0388 = 0;
    debug_printHeapFree();
    return 1;
}
