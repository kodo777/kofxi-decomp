#include "symbols.h"

extern void FUN_002099d0(void (*fn)(int));

/* net_startMatchModeSetup 0x350360, 144 bytes */
/* desc: Resets tasks and loaded resources, sets the side given by the argument and enters scene_ModeSetup for an online match. */
void net_startMatchModeSetup(int arg0)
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
