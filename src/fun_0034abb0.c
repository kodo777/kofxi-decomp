#include "symbols.h"
void net_startScreenEnter(void (*fn)(void));

/* net_recentListSelectInit 0x34ABB0, 48 bytes */
/* desc: Creates the recent list draw task and installs net_recentListSelectLoop. */
void net_recentListSelectInit(void)
{
    task_setOrCreate(net_recentListSelectDraw, 1);
    net_startScreenEnter(net_recentListSelectLoop);
}
