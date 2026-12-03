#include "symbols.h"
extern void net_stageDrawTask(void);
extern void net_lobbyConnectStart(int);

/* net_lobbyConnectInit 0x348550, 64 bytes */
/* desc: Recreates the background task and starts connecting to the next server. */
void net_lobbyConnectInit(void)
{
    task_setOrCreate(net_stageDrawTask, 0);
    scene_setCurrentAndNext((int)FUN_00209ab0, net_lobbyConnectStart);
}
