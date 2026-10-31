#include "symbols.h"

/* FUN_0030d7d0 0x30D7D0, 96 bytes */
int FUN_0030d7d0(void)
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
