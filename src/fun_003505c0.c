#include "symbols.h"

extern int g_1ddfe50;
void FUN_002099d0(void *p);
void net_stageDrawTask(void);

/* net_quitMatchFromPause 0x3505C0, 288 bytes (two functions: 0x3505c0 and 0x3505e0) */
/* desc: Called when quitting from pause: resets the screen, sends the leave packet and returns to the lobby flow. */
void net_quitMatchFromPause(void)
{
    g_9e9478 = 0x100;
    g_1ddfe50 = 0;
    FUN_002099d0(func_003505E0);
}

void func_003505E0(void)
{
    int buf[21];

    net_destroyPromptTasks();
    g_9e9738 = 0;
    task_initPool();
    g_1dfbeb0 = 0;
    g_1dfbeb4 = 0;
    g_1dfbeb8 = 0;
    gfx_setFadeColors(0, 0, 0);
    net_abortCleanupStub();
    slots_releaseAll();
    slots_resetGlobals();
    sys_setMemoryLayout(0);
    net_loadBbmMenuData();
    g_9bd9c0 = 0;
    task_setOrCreate(net_stageDrawTask, 0);
    FUN_001272d8(buf, 0, 84);
    buf[0] = g_3d40b0;
    buf[1] = 1;
    buf[2] = 1;
    FUN_0020fe58(g_1ddeab8, 4416, buf, 84);
    if (g_1dfbea9)
        net_setAwaitReplyNext(net_beginCloseSession);
    else
        net_setAwaitReplyNext(net_requestRoomList);
}
