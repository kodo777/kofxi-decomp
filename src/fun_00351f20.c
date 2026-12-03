#include "symbols.h"
extern void FUN_002099d0(void (*fn)(void));
extern int g_1ddead0;
extern int g_3d40a0;
extern int g_3d4420;
extern int g_1ddff88;
extern int g_1de21d0;

/* fun_00351f20 0x351F20, 112 bytes */
/* desc: waits for the post-battle request to complete, sets reply pointers and continues the result sequence */
void net_resultSendWaitLoop(void)
{
    if (net_getConnState() == 1) {
        g_1ddeab8 = (int)&g_1ddff88;
        g_1ddead0 = (int)&g_3d4420;
        g_3d40a0 = (int)&g_1de21d0;
        FUN_002099d0(net_sendBattleResult);
    }
}
