#include "symbols.h"
extern void FUN_001a81e8(char *s, int n);

extern int g_1dfbe80;
extern int g_1de42fc;
extern char s_4050a0[];

/* fun_00344a80 0x344A80, 80 bytes */
/* desc: Stores the type 1 count and requests the entry count of type 2. */
void net_netcnfRequestDevCount(void)
{
    g_1de42fc = g_1dfbe80;
    FUN_001a81e8(s_4050a0, 2);
    scene_setCurrentAndNext((int)net_netcnfSyncWaitLoop, (SceneFn)net_netcnfRequestNetList);
}
