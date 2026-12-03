#include "symbols.h"

extern int g_1dfbe80;
extern unsigned short g_1dfbe92;
extern void net_startScreenEnter(void (*fn)(void));

/* net_recentListLoadInit 0x34A940, 80 bytes */
/* desc: Clears the recent list state, creates its draw task and enters the request state. */
void net_recentListLoadInit(void)
{
    g_1dfbe90 = 0;
    g_1dfbe92 = 0;
    g_1dfbe80 = 0;
    clearBuf_1de4380();
    task_setOrCreate(net_recentListSelectDraw, 1);
    net_startScreenEnter(net_requestRecentList);
}
