#include "symbols.h"
extern void FUN_001a8b30(int);

extern void net_loadMessageFile(int);
extern char D_343FF0[];
extern void net_netcnfRequestNetCount(int);

/* net_netcnfLoadInit 0x344990, 96 bytes */
/* desc: Shows message 0x23, clears the config buffer and starts the asynchronous BWNETCNF read. */
void net_netcnfLoadInit(void)
{
    net_loadMessageFile(0x23);
    task_setOrCreate(D_343FF0, 1);
    clearBuf_1de4380();
    g_1de4378 = 0;
    FUN_001a8b30(0x1000);
    scene_setCurrentAndNext((int)net_netcnfSyncWaitLoop, net_netcnfRequestNetCount);
}
