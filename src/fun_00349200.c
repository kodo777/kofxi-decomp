#include "symbols.h"
extern void net_startScreenEnter(void (*fn)(void));

/* net_listMenuInit 0x349200, 64 bytes */
/* desc: Resets the cursor, creates the list menu draw task and installs net_listMenuLoop. */
void net_listMenuInit(void)
{
    g_1de4378 = 0;
    task_setOrCreate(net_listMenuDraw, 1);
    net_startScreenEnter(net_listMenuLoop);
}
