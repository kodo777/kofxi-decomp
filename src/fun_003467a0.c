#include "symbols.h"

extern int FUN_0020f2a8(void *p);
extern void FUN_002099d0(void (*fn)(void));
extern void net_errorCloseThirdConn(int);
extern int g_1ddead0;
extern int g_3d40a0;
extern int g_3d4310;
extern int g_1ddff04;
extern int g_1de1158;

/* net_errorCloseSecondConn 0x3467A0, 128 bytes */
/* desc: Closes the second server connection if open, then moves to the third. */
void net_errorCloseSecondConn(void)
{
    if (FUN_0020f2a8(&g_1ddff04) > 0) {
        g_1ddeab8 = (int)&g_1ddff04;
        g_1ddead0 = (int)&g_3d4310;
        g_3d40a0 = (int)&g_1de1158;
        scene_setCurrentAndNext((int)net_closeSessionLoop, net_errorCloseThirdConn);
    } else {
        FUN_002099d0((void (*)(void))net_errorCloseThirdConn);
    }
}
