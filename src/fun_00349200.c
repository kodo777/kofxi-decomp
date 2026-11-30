#include "symbols.h"
extern void FUN_00343460(void (*fn)(void));

/* net_listMenuInit 0x349200, 64 bytes */
/* desc: Resets the cursor, creates the list menu draw task and installs net_listMenuLoop. */
void net_listMenuInit(void)
{
    g_1de4378 = 0;
    task_setOrCreate(net_listMenuDraw, 1);
    FUN_00343460(net_listMenuLoop);
}
