#include "symbols.h"

extern void FUN_002099d0(void (*fn)(int));

/* FUN_00350360 0x350360, 144 bytes */
void FUN_00350360(int arg0)
{
    g_9e9738 = 0;
    task_initPool();
    g_1dfbeb0 = 0;
    g_1dfbeb4 = 0;
    g_1dfbeb8 = 0;
    FUN_00154700();
    g_1dfbdc8 = 0;
    pool_resetSlots9eb900();
    file_resetSceneResources();
    g_9bd9c0 = 0;
    FUN_00155780(arg0);
    g_9bdae0 |= 2;
    FUN_002099d0(scene_ModeSetup);
}
