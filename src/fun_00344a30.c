#include "symbols.h"
extern void FUN_001a81e8(char *s, int n);

extern int g_1dfbe80;
extern int g_1de42f8;
extern char s_4050a0[];

/* fun_00344a30 0x344A30, 80 bytes */
/* desc: Stores the type 0 count and requests the entry count of type 1. */
void net_netcnfRequestIfcCount(void)
{
    g_1de42f8 = g_1dfbe80;
    FUN_001a81e8(s_4050a0, 1);
    scene_setCurrentAndNext((int)net_netcnfSyncWaitLoop, (SceneFn)net_netcnfRequestDevCount);
}
