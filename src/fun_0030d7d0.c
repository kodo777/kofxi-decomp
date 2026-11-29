#include "symbols.h"

/* scene_GamePlayShowsNowLoading 0x30D7D0, 96 bytes */
/* desc: Returns whether the gameplay load should show the NOW LOADING text (not in the demo fight or game modes 13 and 14). */
int scene_GamePlayShowsNowLoading(void)
{
    if (g_sceneId == 0x102) {
        return 0;
    }
    if (g_gameMode == 14) {
        return 0;
    }
    if (g_gameMode == 13) {
        return 0;
    }
    return g_9cb286 != 0;
}
