#include "symbols.h"
extern void FUN_002099d0(void (*fn)(void));

/* net_bootNtguiDelayLoop 0x352000, 48 bytes */
/* desc: waits out the delay before launching NTGUI2.ELF */
void net_bootNtguiDelayLoop(void)
{
    if (net_tickBootDelay() != 0) {
        FUN_002099d0(net_bootNtguiExit);
    }
}
