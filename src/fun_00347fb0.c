#include "symbols.h"

extern int g_1dfbe80;
extern void net_loadMessageFile(int, int, int);
extern void FUN_002099d0(void (*fn)(void));
extern char net_stageDrawTask[];
extern char D_344000[];

/* net_serverSelectQuitConfirmInit 0x347FB0, 112 bytes */
/* desc: Loads message 0x19, creates the menu/dialog tasks and installs net_serverSelectQuitConfirmLoop. */
void net_serverSelectQuitConfirmInit(void)
{
    int v = g_1de4378;
    g_1dfbe80 = v;
    g_1de4378 = 1;
    net_loadMessageFile(0x19, 1, v);
    task_setOrCreate(net_stageDrawTask, 0);
    task_setOrCreate(D_344000, 1);
    FUN_002099d0(net_serverSelectQuitConfirmLoop);
}
