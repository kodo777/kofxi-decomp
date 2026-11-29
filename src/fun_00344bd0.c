#include "symbols.h"
extern void FUN_001a8250(char *s, int n, int a, int b);

extern int g_3d3fc0;
extern int g_1de42fc;
extern char s_4050a0[];

/* fun_00344bd0 0x344BD0, 80 bytes */
/* desc: Requests the type 1 entry list from the network config. */
void net_netcnfRequestIfcList(void)
{
    FUN_001a8250(s_4050a0, 1, g_3d3fc0, g_1de42fc);
    scene_setCurrentAndNext((int)net_netcnfSyncWaitLoop, (SceneFn)net_netcnfRequestDevList);
}
