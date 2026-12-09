#include "symbols.h"

/* sys_releaseSceneSystems 0x343330, 192 bytes */
/* desc: Resets the task, effect, result, character resource and file systems in one pass. */
void sys_releaseSceneSystems(void)
{
    gfx_loadResidentImages();
    FUN_00154700();
    result_resetState();
    side_resetDamageState();
    charRes_resetAll();
    task_initPool();
    actor_resetCollisionQueue();
    actor_resetDrawQueue();
    fx_initAll8();
    sys_clearSceneWorkBuffers();
    slots32_release();
    sys_waitDiscReady();
    g_9bd9a8 = 0;
    g_3663c0 = -1;
    g_3663c8 = -1;
    gfx_swapQueue();
    FUN_003036c0();
    FUN_003036e0();
    pool_resetSlots9eb900();
    file_resetSceneResources();
}
