#include "symbols.h"

extern void FUN_001a48c0(int);
extern char D_343FF0[];
extern void net_netcnfPromptInit(void);

/* desc: Shows the error message held in the counter global and waits for a button before restarting the prompt. */
void net_netcnfErrorInit(void)
{
    FUN_001a48c0(g_1dfbe90);
    task_setOrCreate(D_343FF0, 1);
    scene_setCurrentAndNext((int)net_netcnfConfirmWaitLoop, (SceneFn)net_netcnfPromptInit);
}
