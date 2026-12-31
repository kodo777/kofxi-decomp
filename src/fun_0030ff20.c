#include "symbols.h"
extern void FUN_0014b8a0(int, int);
extern void FUN_0033ae30(void);

extern int g_9bda38;
extern int g_9bda40;
extern unsigned char g_9bda50;
extern unsigned char g_415d20;
extern char s_403718[], s_403720[];
extern void scene_GamePlayDrawModeInfo(void);
extern void side_applyPendingTaskStates(int);
extern void FUN_0014e3f0(int, int);
extern int side_judgeMatchWinner(void);

/* scene_GamePlayFightLoop 0x30FF20, 656 bytes */
/* desc: Per-frame fight state that detects KO or time over, spawns the telop task, decides the winner and moves to the finish
 * state. */
void scene_GamePlayFightLoop(int arg)
{
    FUN_0033ae30();
    scene_GamePlayDrawModeInfo();
    gfx_resetDepthCounters();
    side_applyPendingTaskStates(arg);
    challenge_updateFight();
    if (g_1d4d918 & 0x80) {
        g_1d4d918 |= 0x100;
    } else if (g_1d4d918 & 0x40000) {
        g_1d4d918 |= 0x10000;
        FUN_0014e3f0(0x127, 0);
    }
    if (g_1d4d918 & 0x100) {
        ((HudCtrlWork *)task_create(hud_koMessageTask, s_403718, 0x39, 3, 0)->work)->state = 0;
    } else if (g_1d4d918 & 0x10000) {
        ((unsigned char *)task_create(FUN_00191d00, s_403720, 0x39, 3, 0)->work)[1] = 0;
    }
    if (g_sceneId == 0x102) {
        if (--g_9bda38 <= 0) {
            side_setReady();
            scene_change(scene_GamePlayFinishPoseLoop, arg);
            return;
        }
    }
    if (g_1d4d918 & 0x10100) {
        side_setReady();
        g_9bda50 = 3;
        switch (side_judgeMatchWinner()) {
        case 0:
            g_sides[0].b06 = 1;
            g_sides[1].b06 = 0;
            g_9bda50 = 0;
            if (g_gameMode != 8) {
                g_415d20 = 1;
                FUN_0014b8a0(g_sides[0].member[g_sides[0].b03].m01, 0);
            }
            break;
        case 1:
            g_sides[0].b06 = 0;
            g_sides[1].b06 = 1;
            g_9bda50 = 1;
            if (g_gameMode != 8) {
                g_415d20 = 1;
                FUN_0014b8a0(g_sides[1].member[g_sides[1].b03].m01, 1);
            }
            break;
        default:
            g_sides[0].b06 = 0;
            g_sides[1].b06 = 0;
            g_9bda50 = 2;
            break;
        }
        g_9bda40 = 900;
        scene_change(scene_GamePlayFinishPoseLoop, arg);
    }
}
