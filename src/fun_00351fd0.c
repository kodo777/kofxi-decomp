#include "symbols.h"
extern void FUN_002099d0(void (*fn)(void));

/* net_bootNtguiInit 0x351FD0, 48 bytes */
/* desc: starts the delay before launching NTGUI2.ELF */
void net_bootNtguiInit(void)
{
    net_setBootDelay();
    FUN_002099d0(net_bootNtguiDelayLoop);
}
