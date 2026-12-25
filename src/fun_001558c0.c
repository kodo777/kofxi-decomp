#include "symbols.h"

/* sys_resetForScene 0x1558C0, 128 bytes */
void sys_resetForScene(void)
{
    gfx_setFadeColors(0, 0, 0);
    task_initPool();
    slots_resetGlobals();
    slots_releaseAll();
    slots32_release();
    gfx_stopTextureLoadStub();
    g_9bd9a8 = 0;
    g_9bd3a8 = 0;
    g_3663c0 = -1;
    g_3663c8 = -1;
    gfx_swapQueue();
}
