#include "symbols.h"
extern void scene_GamePlayPracticeNextRound(int);
extern void FUN_0030e8d0(int);

extern char s_403618[];
extern int g_9bda40;
extern unsigned char g_9bda50;
extern unsigned char g_9b4820;
extern short g_9bda68;
extern unsigned char g_9bdb10;
extern void side_applyPendingTaskStates(int);
extern void scene_GamePlayDrawModeInfo(void);
extern int side_countRemainingMembers(unsigned char);
extern void scene_GamePlayAddWinBonus(int *p);

/* scene_GamePlayRoundResultLoop 0x3106E0, 1776 bytes */
/* desc: Updates side state after a round according to play style and chooses the next round or the end of the match. */
void scene_GamePlayRoundResultLoop(int arg0)
{
    int i;
    int n;
    int s0;
    unsigned char *p;
    unsigned char r;
    unsigned char t;

    gfx_resetDepthCounters();
    side_applyPendingTaskStates(arg0);
    if (g_gameMode != 7) {
        scene_GamePlayDrawModeInfo();
    }
    n = g_9bda40 - 1;
    g_9bda40 = n;
    if (!(g_9b4820 & 1) && n > 0) {
        return;
    }
    gfx_setFadeColors(0, 0, 0);
    p = (unsigned char *)g_sides;
    for (i = 0; i < 4; i++) {
        unsigned char c;
        *(int *)(p + 0x4c) = *(int *)(p + 0x44);
        if ((g_9bdb10 & 3) != 3) {
            *(int *)(p + 0x244) += g_9bda68;
            *(signed char *)(p + 0x242) += 1;
        }
        c = p[5];
        if (c != side_countRemainingMembers(i)) {
            *(signed char *)(p + 0x242) = 0;
        }
        p += 0x248;
    }
    if (g_gameMode == 8) {
        gfx_setStringColor(-1);
        gfx_drawStringf(14, 14, 15.5, 12, s_403618);
        scene_change(scene_GamePlayPracticeNextRound, arg0);
        return;
    }
    if (g_settings.playStyle != 0) {
        if (g_settings.playStyle == 2) {
            switch (g_9bda50) {
            case 0:
                scene_GamePlayAddWinBonus((int *)&g_sides[0]);
                break;
            case 1:
                scene_GamePlayAddWinBonus((int *)&g_sides[1]);
                break;
            }
            for (i = 0; i < 2; i++) {
                if (g_sides[i].b06 == 0) {
                    g_sides[i].member[g_sides[i].b03].s08 = -1;
                }
            }
            s0 = 0;
            for (i = 0; i < 2; i++) {
                if (side_countRemainingMembers(i) == 0) {
                    s0 += i + 1;
                }
            }
            switch (s0) {
            case 0:
                g_9bda00 += 1;
                scene_change(FUN_0030e8d0, arg0);
                return;
            case 1:
                g_sides[0].b06 = 0;
                g_sides[1].b06 = 1;
                g_9bda50 = 1;
                break;
            case 2:
                g_sides[0].b06 = 1;
                g_sides[1].b06 = 0;
                g_9bda50 = 0;
                break;
            case 3:
                if (g_9bda00 != -1) {
                    g_sides[0].member[g_sides[0].b03].s08 = 0;
                    g_sides[1].member[g_sides[1].b03].s08 = 0;
                    g_9bda00 = -1;
                    scene_change(FUN_0030e8d0, arg0);
                    return;
                }
                g_sides[0].b06 = 0;
                g_sides[1].b06 = 0;
                g_9bda50 = 3;
                break;
            }
        } else if (g_settings.playStyle == 1) {
            switch (g_9bda50) {
            case 0:
                g_sides[0].b2c += 1;
                scene_GamePlayAddWinBonus((int *)&g_sides[0]);
                break;
            case 1:
                g_sides[1].b2c += 1;
                scene_GamePlayAddWinBonus((int *)&g_sides[1]);
                break;
            case 2:
            case 3:
                g_sides[0].b2c += 1;
                g_sides[1].b2c += 1;
                break;
            }
            s0 = 0;
            for (i = 0; i < 2; i++) {
                if (g_settings.opt4 < g_sides[i].b2c) {
                    s0 += i + 1;
                }
            }
            if (s0 == 3) {
                if (g_sides[0].b2c > g_sides[1].b2c) {
                    s0 = 1;
                }
                if (g_sides[1].b2c > g_sides[0].b2c) {
                    s0 = 2;
                }
            }
            switch (s0) {
            case 0:
                g_9bda00 += 1;
                scene_change(FUN_0030e8d0, arg0);
                return;
            case 1:
                g_sides[0].b06 = 1;
                g_sides[1].b06 = 0;
                g_9bda50 = 0;
                break;
            case 2:
                g_sides[0].b06 = 0;
                g_sides[1].b06 = 1;
                g_9bda50 = 1;
                break;
            case 3:
                if (g_9bda00 != -1) {
                    g_9bda00 = -1;
                    scene_change(FUN_0030e8d0, arg0);
                    return;
                }
                g_sides[0].b06 = 0;
                g_sides[1].b06 = 0;
                g_9bda50 = 3;
                break;
            }
        } else {
            r = sides_getCpuMask();
            t = r;
            switch (g_9bda50) {
            case 0:
                if (t & 1) {
                    g_sides[0].b06 = 1;
                    g_sides[1].b06 = 0;
                    g_9bda50 = 0;
                } else {
                    scene_GalleryUnlockOpponentChara();
                    scene_GamePlayRecordMembers(1);
                    scene_change(FUN_0030e8d0, arg0);
                    return;
                }
                break;
            case 1:
                if (t & 2) {
                    g_sides[0].b06 = 0;
                    g_sides[1].b06 = 1;
                    g_9bda50 = 1;
                } else {
                    scene_GalleryUnlockOpponentChara();
                    scene_GamePlayRecordMembers(0);
                    scene_change(FUN_0030e8d0, arg0);
                    return;
                }
                break;
            case 2:
            case 3:
                g_sides[0].b06 = 0;
                g_sides[1].b06 = 0;
                g_9bda50 = 3;
                break;
            }
        }
    }
    n = sides_getCpuMask() & 0xff;
    if (n != 0) {
        t = n;
        if ((t & 1) && g_sides[1].b06 != 0) {
            scene_GamePlayRecordMembers(0);
        }
        if ((t & 2) && g_sides[0].b06 != 0) {
            scene_GamePlayRecordMembers(1);
        }
        scene_advanceBattleIndex();
    }
    scene_getBattleOutcome();
    scene_change(scene_GamePlayNextRoundLoop, arg0);
}
