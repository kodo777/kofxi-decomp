#include "symbols.h"

extern int FUN_0020f2a8(void *p);
extern void FUN_002099d0(void (*fn)(void));
extern void net_reconnectPromptInit(int);
extern int g_1ddead0;
extern int g_3d40a0;
extern int g_3d4420;
extern int g_1ddff04;
extern int g_1ddff88;
extern int g_1de21d0;

/* net_errorCloseThirdConn 0x346820, 128 bytes */
/* desc: Closes the third server connection and continues the error teardown. */
void net_errorCloseThirdConn(void)
{
    if (FUN_0020f2a8(&g_1ddff04) > 0) {
        g_1ddeab8 = (int)&g_1ddff88;
        g_1ddead0 = (int)&g_3d4420;
        g_3d40a0 = (int)&g_1de21d0;
        scene_setCurrentAndNext((int)net_closeSessionLoop, net_reconnectPromptInit);
    } else {
        FUN_002099d0((void (*)(void))net_reconnectPromptInit);
    }
}
