#include "symbols.h"
extern void net_startScreenEnter(void (*fn)(void));
extern void FUN_003433f0(void);

/* fun_00348d80 0x348D80, 112 bytes */
/* desc: Loads the menu data, creates the option menu tasks and enters its loop. */
void net_optionMenuSetup(void)
{
    sys_setMemoryLayout(0);
    net_loadBbmMenuData();
    g_9bd9c0 = 0;
    g_gameMode = 12;
    task_setOrCreate(FUN_003433f0, 0);
    task_setOrCreate(net_optionMenuDraw, 1);
    g_1dfbe90 = 0;
    net_startScreenEnter(net_optionMenuLoop);
}
