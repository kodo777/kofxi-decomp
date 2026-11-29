#include "symbols.h"
extern void FUN_001a81e8(char *s, int b);

extern char s_4050a0[];

/* net_netcnfRequestNetCount 0x3449F0, 64 bytes */
/* desc: Requests the entry count of type 0 from mc0:/BWNETCNF/BWNETCNF. */
void net_netcnfRequestNetCount(void)
{
    FUN_001a81e8(s_4050a0, 0);
    scene_setCurrentAndNext((int)net_netcnfSyncWaitLoop, (SceneFn)net_netcnfRequestIfcCount);
}
