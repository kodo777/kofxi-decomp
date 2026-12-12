#include "symbols.h"

extern unsigned short pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern int FUN_0020f2a8(void *p);
extern void FUN_002099d0(void (*fn)(void));
extern int g_1ddead0;
extern int g_3d40a0;
extern int g_1ddfe80;
extern int g_3d4200;
extern int g_1de00e0;

/* net_errorConfirmLoop 0x3466F0, 176 bytes */
/* desc: Waits for the confirm button on the network error message, then closes the first connection if it is open. */
void net_errorConfirmLoop(void)
{
    if (pad_readButtons(3, 0, 0) & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        if (FUN_0020f2a8(&g_1ddfe80) > 0) {
            g_1ddeab8 = (int)&g_1ddfe80;
            g_1ddead0 = (int)&g_3d4200;
            g_3d40a0 = (int)&g_1de00e0;
            scene_setCurrentAndNext((int)net_closeSessionLoop, (SceneFn)net_errorCloseSecondConn);
        } else {
            FUN_002099d0(net_errorCloseSecondConn);
        }
    }
}
