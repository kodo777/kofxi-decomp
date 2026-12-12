#include "symbols.h"

extern int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(SceneFn fn);

/* fun_003445c0 0x3445C0, 80 bytes */
/* desc: Waits for the confirm button on a network-config message, then switches to the stored next state. */
void net_netcnfConfirmWaitLoop(void)
{
    if (pad_readButtons(3, 0, 0x2000) != 0) {
        FUN_0014e3f0(0x126, 0);
        FUN_002099d0(g_92f78c);
    }
}
