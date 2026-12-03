#include "symbols.h"

extern int g_1dfbe80;
extern void net_loadMessageFile(int, int, int);
extern void FUN_002099d0(void (*fn)(void));
extern char net_stageDrawTask[];
extern char D_344000[];

/* net_serverDeleteConfirmInit 0x347E30, 112 bytes */
/* desc: Saves the selection and opens the deletion prompt for a server list entry. */
void net_serverDeleteConfirmInit(void)
{
    int v = g_1de4378;
    g_1dfbe80 = v;
    g_1de4378 = 1;
    net_loadMessageFile(0x18, 1, v);
    task_setOrCreate(net_stageDrawTask, 0);
    task_setOrCreate(D_344000, 1);
    FUN_002099d0(net_serverDeleteConfirmLoop);
}
