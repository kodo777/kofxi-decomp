#include "symbols.h"

void FUN_0014e3f0(int, int);
void FUN_002099d0(SceneFn fn);
int pad_readButtons(int, int, int);

/* net_netcnfConfirmTimedWaitLoop 0x344650, 128 bytes */
/* desc: Switches to the stored next state when the countdown expires or confirm is pressed. */
void net_netcnfConfirmTimedWaitLoop(void)
{
    volatile unsigned short *t = (volatile unsigned short *)&g_1dfbe90;
    *t -= 1;
    if (*t == 0) {
        FUN_0014e3f0(0x126, 0);
        FUN_002099d0(g_92f78c);
    }
    if (pad_readButtons(3, 0, 0x2000) != 0) {
        FUN_0014e3f0(0x126, 0);
        FUN_002099d0(g_92f78c);
    }
}
