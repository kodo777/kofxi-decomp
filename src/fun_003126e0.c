#include "symbols.h"

extern int g_1da29d0;
extern int g_1da29dc;
extern short g_1dfbe92;
extern void FUN_00273e90(int *p);
extern void FUN_00273a80(int a);
extern void FUN_002099d0(void (*fn)(void));

/* net_authErrorShutdownWait 0x3126E0, 96 bytes */
/* desc: Waits for the authentication status to allow a second shutdown call, then starts the delay state. */
void net_authErrorShutdownWait(void)
{
    g_1da29dc = 0;
    FUN_00273e90(&g_1da29d0);
    if (g_1da29d0 == 2) {
        FUN_00273a80(2);
        g_1dfbe92 = 30;
        FUN_002099d0(net_authErrorDelayLoop);
    }
}
