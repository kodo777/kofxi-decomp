#include "symbols.h"

/* FUN_001347f0 0x1347F0, 96 bytes */
int FUN_001347f0(void)
{
    if (g_sceneId == 0x102) {
        return 0;
    }
    if (g_gameMode == GM_NETWORK_14) {
        return 0;
    }
    if (g_gameMode == GM_NETWORK_13) {
        return 0;
    }
    return g_9cb286 == 2;
}
