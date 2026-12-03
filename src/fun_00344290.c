#include "symbols.h"
extern void FUN_0010caf0(int, int);
extern int FUN_0010cb50(void);
extern void FUN_00154700(void);
extern void FUN_002099d0(void (*fn)(void));

/* net_exitToMainMenu 0x344290, 128 bytes */
/* desc: Resets the task pool and network globals and switches to the main menu scene. */
void net_exitToMainMenu(void)
{
    g_9e9738 = 0;
    task_initPool();
    g_1dfbeb0 = 0;
    g_1dfbeb4 = 0;
    g_1dfbeb8 = 0;
    g_9e9478 = 0;
    FUN_0010caf0(FUN_0010cb50(), 0x18);
    FUN_00154700();
    g_9bd9c0 = 0;
    g_9bdae0 |= 2;
    FUN_002099d0(scene_MainMenu_D);
}
