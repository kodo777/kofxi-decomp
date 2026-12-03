#include "symbols.h"
extern void FUN_0010caf0(int, int);
extern int FUN_0010cb50(void);
extern void net_resetPingPongBar(int);
extern void net_startScreenEnterFade(void *);
extern void net_stageDrawTask(void);
extern char D_344550[];
extern char D_3443F0[];

/* fun_00344310 0x344310, 112 bytes */
/* desc: Creates the network boot menu tasks and enters its loop with a fade transition. */
void net_bootMenuInit(void)
{
    g_9e9478 = 1;
    g_1de4378 = 0;
    net_resetPingPongBar(1);
    FUN_0010caf0(FUN_0010cb50(), 0x25);
    task_setOrCreate(net_stageDrawTask, 0);
    task_setOrCreate(D_344550, 1);
    net_startScreenEnterFade(D_3443F0);
}
