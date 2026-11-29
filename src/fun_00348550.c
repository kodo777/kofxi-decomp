#include "symbols.h"
extern void FUN_003433f0(void);
extern void FUN_00348590(int);

/* net_lobbyConnectInit 0x348550, 64 bytes */
/* desc: Recreates the background task and starts connecting to the next server. */
void net_lobbyConnectInit(void)
{
    task_setOrCreate(FUN_003433f0, 0);
    scene_setCurrentAndNext((int)FUN_00209ab0, FUN_00348590);
}
