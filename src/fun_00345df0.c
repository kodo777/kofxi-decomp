#include "symbols.h"

extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern void net_stageDrawTask(void);
extern char D_343FF0[];

/* net_getIfState 0x345DF0 */
/* desc: Queries the state of the current interface id. */
int net_getIfState(void)
{
    return FUN_00221a58(g_3d40a8);
}

/* FUN_00345e00 0x345E00 */
void FUN_00345e00(void)
{
    net_loadMessageFile(0x12);
    task_setOrCreate((void *)net_stageDrawTask, 0);
    task_setOrCreate(D_343FF0, 1);
    FUN_002099d0(net_connectStartLoop);
}
