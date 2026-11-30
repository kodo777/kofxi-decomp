#include "symbols.h"

extern void FUN_002099d0(void (*fn)(void));
extern volatile unsigned short g_1dfbe92;

/* net_authErrorDelayLoop 0x312740, 80 bytes */
/* desc: Counts down a short delay before the error screen accepts input. */
void net_authErrorDelayLoop(void)
{
    g_1dfbe92 = g_1dfbe92 - 1;
    if (g_1dfbe92 == 0) {
        FUN_002099d0(net_authErrorConfirmLoop);
    }
}
