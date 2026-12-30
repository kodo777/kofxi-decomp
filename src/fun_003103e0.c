#include "symbols.h"
extern int challenge_finishIfDecided(int);

extern int g_9bda38;
extern int g_9bda40;
extern volatile char g_9b4820;
extern void side_applyPendingTaskStates(int);
extern void scene_GamePlayDrawModeInfo(void);

/* scene_GamePlayRoundEndWaitLoop 0x3103E0, 304 bytes */
/* desc: Waits on a timer or flag at the end of a round, then starts the transition to the round result state. */
void scene_GamePlayRoundEndWaitLoop(int arg)
{
    gfx_resetDepthCounters();
    side_applyPendingTaskStates(arg);
    scene_GamePlayDrawModeInfo();
    if (g_sceneId == 0x102) {
        if (--g_9bda38 <= 0) {
            gfx_createSlideBoxPair(0, arg);
            g_9b4820 = 0;
            g_9bda40 = 300;
            scene_change(scene_GamePlayRoundResultLoop, arg);
            return;
        }
    }
    g_9bda40--;
    if ((g_1d4d918 & 0x40) || g_9bda40 <= 0 || g_gameMode == 8) {
        if (g_gameMode != 7 || !challenge_finishIfDecided(arg)) {
            gfx_createSlideBoxPair(0, arg);
            g_9b4820 = 0;
            g_9bda40 = 300;
            scene_change(scene_GamePlayRoundResultLoop, arg);
        }
    }
}
