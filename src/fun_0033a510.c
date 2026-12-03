#include "symbols.h"
#include "scene.h"

/* practice_quitToModeSetup 0x33A510, 224 bytes */
/* desc: Tears down the practice fight and sets the mode setup scene again. */
void practice_quitToModeSetup(void)
{
    pool_resetSlots9eb900();
    file_resetSceneResources();
    side_deactivateAll();
    side_resetAll();
    g_9bdab9 = 1;
    g_9bdab8[0] = 1;
    g_sides[1].b0a = 1;
    g_sides[0].b0a = 1;
    g_sides[1].h16 = 0;
    g_sides[0].h16 = 0;
    g_9bdb10 = 3;
    side_clearStats();
    practice_clearInputPlayFlags();
    g_1dde8d8 = 0;
    g_1dde8d0 = 0;
    task_initPool();
    slots_releaseAll();
    scene_setCurrent((int)scene_ModeSetup);
    pause_close();
    g_1d11d40 = 0;
    gfx_setFadeColors(0, 0, 0);
    g_9b6dc0 = 0;
    g_92f0f8 = 0;
}
