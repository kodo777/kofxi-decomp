#include "symbols.h"

extern void director_resetBanks(void);
extern void file_resetLoadStatus(void);
extern int director_getCtrlSignal(int a, int b);
extern int director_isCtrlDone(int a, int b);
extern void fillFloatRamp(float a, float b, int c, int d);
extern void side_resetByMode(void);
extern int stage_loadData(void);
extern void FUN_001284a8(char *, ...);
extern char s_403e10[];
extern short g_1dcf370;
extern unsigned char g_9bced0;
extern unsigned char g_1dc03e8;
extern int g_1dc0380;
extern int g_1dc0388;
extern unsigned char g_9bd9a0;
extern int g_1dc03a0[6];
extern void *g_1dc03c0[6];

/* scene_GamePlayLoadStep 0x320900, 1120 bytes */
/* desc: Runs one step of the staged GamePlay asset load and returns 1 when it is finished. */
int scene_GamePlayLoadStep(void)
{
    int tbl[17] = { 5, 6, 7, 8, 9, 10, 11, 12, 13, 16, 17, 18, 19, 20, 21, 22, 23 };
    int i, j, base;
    Side *s;

    if ((director_getCtrlSignal(0, 0) & 0xffff) != 0xffff) {
        director_createCtrlTask(tbl[g_stageId], 1, 0);
    }
    g_1dc0380++;
    switch (g_1dc03e0) {
    case 0:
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
        g_1dc0380 = 0;
        for (i = 0, base = 0, s = g_sides; i < 2; i++, base += 3, s = (Side *)((char *)s + 0x248)) {
            unsigned char *p;
            for (j = 0, p = (unsigned char *)s; j < 3; j++, p += 0x20) {
                int k = j + base;
                g_1dc03a0[k] = k;
                g_1dc03c0[k] = p + 0x14c;
                FUN_00311250(p[0x14d]);
            }
        }
        g_1dc03e0++;
        break;
    case 1:
        side_resetByMode();
        if (scene_GamePlayLoadScreenStep()) {
            fillFloatRamp(2.6f, 0.0001f, 256, 383);
            fillFloatRamp(15.0f, 0.01f, 384, 511);
            director_createCtrlTask(1, 1, 0);
            director_createCtrlTask(0, 1, 0);
            g_1dc03e0++;
        }
        break;
    case 2:
        if (stage_loadData()) g_1dc03e0 = 13;
        break;
    case 3:
        stage_createTasks();
        cam_resetScroll();
        g_1dc03e0++;
        break;
    case 4:
        if (scene_GamePlayLoadPackSlot5Step()) g_1dc03e0++;
        break;
    case 5:
        if (scene_GamePlayLoadPackImagesStep()) g_1dc03e0++;
        break;
    case 6:
        if (scene_GamePlayBindPackEntry5()) g_1dc03e0++;
        break;
    case 7:
        if (gfx_loadCyclePalettes()) g_1dc03e0++;
        break;
    case 8:
        if (scene_GamePlayBindPackEntries()) g_1dc03e0++;
        break;
    case 9:
        if (scene_GamePlayLoadResources(&g_1dc03e8)) g_1dc03e0++;
        break;
    case 10:
        director_createCtrlTask(14, 1, 0);
        g_1dc03e0++;
        break;
    case 11:
        if (director_isCtrlDone(14, 0)) g_1dc03e0++;
        break;
    case 12:
        g_1dc0388 = 0;
        debug_printHeapFree();
        FUN_001284a8(s_403e10, g_1dc0380);
        return 1;
    case 13:
        if (snd_pollStageBankLoad(g_stageId)) g_1dc03e0 = 3;
        break;
    }
    return 0;
}
