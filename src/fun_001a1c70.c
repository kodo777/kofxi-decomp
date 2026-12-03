#include "symbols.h"

extern void file_invalidateLoadCache(void);
extern void practice_clearInputPlayFlags(void);

/* sys_resetGameGlobals 0x1A1C70, 160 bytes */
/* desc: resets the game mode to arcade and clears the global game state variables */
void sys_resetGameGlobals(void)
{
    g_gameMode = GM_ARCADE;
    g_9e9738 = 0;
    g_9e9770 = 0;
    g_9e9758 = 0;
    g_9e9750 = 0;
    g_9e9760 = 0;
    g_9be4a0 = 0;
    g_9be498 = 0;
    g_9e9748 = 0;
    g_9bd590 = 0;
    g_9e95c0 = 0;
    g_9e95c8 = 0;
    file_invalidateLoadCache();
    scene_GalleryInit();
    practice_clearInputPlayFlags();
    g_9bda58[0] = 0;
    g_9bda58[1] = 0;
}
