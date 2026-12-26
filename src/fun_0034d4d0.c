#include "symbols.h"

extern void FUN_0010f948(char *s);
extern char s_405240[];
extern void net_stageDrawTask(void);
void FUN_0034d590(void);

/* FUN_0034d4d0 0x34D4D0, 188 bytes: resets screen and tasks for the network fight demo end ("NET_FIGHT_DEMO_END") */
void FUN_0034d4d0(void)
{
    FUN_0010f948(s_405240);
    FUN_00154700();
    net_destroyPromptTasks();
    g_9e9738 = 0;
    task_initPool();
    g_1dfbeb0 = 0;
    g_1dfbeb4 = 0;
    g_1dfbeb8 = 0;
    gfx_setFadeColors(0, 0, 0);
    slots_releaseAll();
    slots_resetGlobals();
    g_9e9478 = 0x100;
    sys_setMemoryLayout(0);
    net_loadBbmMenuData();
    g_9bd9c0 = 0;
    task_setOrCreate(net_stageDrawTask, 0);
    scene_setCurrentAndNext((int)FUN_00209ab0, (SceneFn)FUN_0034d590);
}
