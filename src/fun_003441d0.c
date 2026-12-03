#include "symbols.h"
extern void FUN_0010caf0(int, int);
extern int FUN_0010cb50(void);
extern void FUN_002099d0(void (*fn)(void));
extern void D_3441F0(int);

/* net_bootMenuEnter 0x3441D0 */
/* desc: Entry state of the network menu that goes through net_showBootMenuPrompt to the setup which loads the BBM menu data. */
void net_bootMenuEnter(void)
{
    scene_setCurrentAndNext((int)net_showBootMenuPrompt, (SceneFn)D_3441F0);
}

/* 0x3441F0 */
void D_3441F0(int a)
{
    FUN_0010caf0(FUN_0010cb50(), 0x25);
    net_destroyPromptTasks();
    g_9e9738 = 0;
    task_initPool();
    g_1dfbeb0 = 0;
    g_1dfbeb4 = 0;
    g_1dfbeb8 = 0;
    gfx_setFadeColors(0, 0, 0);
    g_9e9478 = 1;
    sys_setMemoryLayout(0);
    net_loadBbmMenuData();
    g_9bd9c0 = 0;
    FUN_002099d0(net_bootMenuInit);
}
