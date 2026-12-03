#include "symbols.h"
extern int FUN_00221870(int);
extern void FUN_002099d0(void (*fn)(void));

/* fun_003463d0 0x3463D0, 80 bytes */
/* desc: Stops the interface, finishing immediately on failure or else waiting for it to stop. */
void net_disconnectStop(void)
{
    if (FUN_00221870(g_3d40a8) == 0) {
        net_disconnectExit();
        return;
    }
    FUN_002099d0(net_disconnectWaitStopLoop);
}
