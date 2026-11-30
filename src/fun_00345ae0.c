#include "symbols.h"

/* net_netcnfDeleteCancelInit 0x345AE0, 64 bytes */
extern void net_loadMessageFile(int);
extern char D_343FF0[];
extern void net_netcnfPromptInit(void);

/* desc: Shows message 0x31 after the delete question is declined and waits before restarting the prompt. */
void net_netcnfDeleteCancelInit(void)
{
    net_loadMessageFile(0x31);
    task_setOrCreate(D_343FF0, 1);
    scene_setCurrentAndNext((int)net_netcnfConfirmWaitLoop, (SceneFn)net_netcnfPromptInit);
}
