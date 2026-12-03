#include "symbols.h"
extern void net_loadMessageFile(int);
extern void FUN_002099d0(void *);
extern void net_stageDrawTask(void);
extern char D_344000[];

/* desc: Resets the screen, shows message 0x22 with a yes/no box and enters the prompt loop of the network-config load. */
void net_netcnfPromptInit(void) {
    net_destroyPromptTasks();
    g_9e9738 = 0;
    task_initPool();
    g_1dfbeb0 = 0;
    g_1dfbeb4 = 0;
    g_1dfbeb8 = 0;
    gfx_setFadeColors(0, 0, 0);
    net_loadMessageFile(0x22);
    task_setOrCreate(net_stageDrawTask, 0);
    task_setOrCreate(D_344000, 1);
    g_1de4378 = 0;
    FUN_002099d0(net_netcnfPromptLoop);
}
