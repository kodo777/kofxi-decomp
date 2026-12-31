#include "symbols.h"

extern char s_403618[];
extern int g_9bda48;
extern int g_9bda10;

/* scene_GamePlayLoadWaitLoop 0x30D830, 576 bytes */
/* desc: First gameplay state: optionally draws NOW LOADING, waits for loading to finish, then moves to the next gameplay state. */
void scene_GamePlayLoadWaitLoop(int arg0)
{
    if (scene_GamePlayShowsNowLoading() != 0) {
        switch (g_9bda48) {
        case 0:
        case 1:
            scene_GamePlayResetLoadStep();
            gfx_setStringColor(-1);
            gfx_drawStringf(14, 14, 15.5, 12, s_403618);
            g_9bdae0 |= 2;
            g_9bda48 += 1;
            break;
        case 2:
            if (scene_GamePlayLoadAll() != 0) {
                g_9bda48 += 1;
            }
            break;
        case 3:
            if ((g_9bdb10 & 3) == 3) {
                g_9bda10 += 1;
            }
            if (g_gameMode == 13) {
                net_startFightSync((int)scene_GamePlayFightSetup);
            } else {
                scene_change((SceneFn)scene_GamePlayFightSetup, arg0);
            }
            g_9bda48 = 0;
            break;
        }
    } else {
        switch (g_9bda48) {
        case 0:
            scene_GamePlayResetLoadStep();
            g_9bda48 += 1;
            break;
        case 1:
            if (scene_GamePlayLoadStep() != 0) {
                g_9bda48 += 1;
            }
            break;
        case 2:
            if ((g_9bdb10 & 3) == 3) {
                g_9bda10 += 1;
            }
            if (g_gameMode == 13) {
                net_startFightSync((int)scene_GamePlayFightSetup);
            } else {
                scene_change((SceneFn)scene_GamePlayFightSetup, arg0);
            }
            g_9bda48 = 0;
            break;
        }
    }
}
