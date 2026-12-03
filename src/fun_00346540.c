#include "symbols.h"
extern int FUN_00221870(int);
extern void FUN_002099d0(void (*fn)(void));

/* fun_00346540 0x346540, 80 bytes */
/* desc: Waits for interface state 6, stops the interface and waits for it to go down. */
void net_shutdownWaitUpLoop(void)
{
    if (FUN_00221a58(g_3d40a8) == 6) {
        FUN_00221870(g_3d40a8);
        FUN_002099d0(net_shutdownExit);
    }
}
