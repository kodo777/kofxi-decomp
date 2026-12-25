#include "symbols.h"

/* scene_resetSystems 0x155940, 160 bytes */
/* desc: between scenes: clears fade, tasks, sound slots and graphics queues */
void scene_resetSystems(void)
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
    FUN_003036c0();
    FUN_003036e0();
    gfx_resetKeyedTable();
    gfx_clearPrimQueue();
}
