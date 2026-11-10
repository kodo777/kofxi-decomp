#include "symbols.h"
#include "scene.h"

void FUN_001a0910(void);
void FUN_001a0430(void);

/* FUN_0033a510 0x33A510, 224 bytes */
void FUN_0033a510(void)
{
    FUN_001a4b00();
    FUN_0032c7d0();
    FUN_001a0910();
    FUN_001a0430();
    g_9bdab9 = 1;
    g_9bdab8[0] = 1;
    g_sides[1].b0a = 1;
    g_sides[0].b0a = 1;
    g_sides[1].h16 = 0;
    g_sides[0].h16 = 0;
    g_9bdb10 = 3;
    side_clearStats();
    FUN_0033ba10();
    g_1dde8d8 = 0;
    g_1dde8d0 = 0;
    task_initPool();
    slots_releaseAll();
    FUN_00156380((int)scene_ModeSetup);
    FUN_00305940();
    g_1d11d40 = 0;
    gfx_setFadeColors(0, 0, 0);
    g_9b6dc0 = 0;
    g_92f0f8 = 0;
}
