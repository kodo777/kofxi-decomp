#include "symbols.h"
extern void net_startScreenEnter(void (*fn)(void));

/* net_optionMenuInit 0x348D40, 64 bytes */
/* desc: Creates the option menu draw task, resets the cursor and installs net_optionMenuLoop. */
void net_optionMenuInit(void)
{
    task_setOrCreate(net_optionMenuDraw, 1);
    g_1dfbe90 = 0;
    g_1de4378 = 0;
    net_startScreenEnter(net_optionMenuLoop);
}
