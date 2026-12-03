#include "symbols.h"

extern int g_1dfbe80;
extern unsigned short g_1dfbe92;
extern void net_startScreenEnter(void (*fn)(void));

/* FUN_0034a940 0x34A940, 80 bytes */
void FUN_0034a940(void)
{
    g_1dfbe90 = 0;
    g_1dfbe92 = 0;
    g_1dfbe80 = 0;
    clearBuf_1de4380();
    task_setOrCreate(net_recentListSelectDraw, 1);
    net_startScreenEnter(FUN_0034a990);
}
