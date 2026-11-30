#include "symbols.h"
extern void FUN_001a8250(char *s, int n, int a, int b);

extern int g_3d4000;
extern int g_1de4300;
extern char s_4050a0[];

/* fun_00344c20 0x344C20, 80 bytes */
/* desc: Requests the type 2 entry list from the network config. */
void net_netcnfRequestDevList(void)
{
    FUN_001a8250(s_4050a0, 2, g_3d4000, g_1de4300);
    scene_setCurrentAndNext((int)net_netcnfSyncWaitLoop, (SceneFn)net_netcnfRequestEntryInit);
}
