#include "symbols.h"

/* hud_isVersusMode 0x192D60, 64 bytes */
/* desc: Returns 1 if the game mode is arcade versus, single play versus or team play versus. */
int hud_isVersusMode(void)
{
    if (g_gameMode != 5 && g_gameMode != 3 && g_gameMode != 1) {
        return 0;
    }
    return 1;
}
