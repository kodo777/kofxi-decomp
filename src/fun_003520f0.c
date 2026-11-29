#include "symbols.h"
extern void FUN_002099d0(void (*fn)(void));

/* net_bootNf25Init 0x3520f0, 48 bytes */
/* desc: starts the delay before launching NF25_CD.ELF */
void net_bootNf25Init(void)
{
    net_setBootDelay();
    FUN_002099d0(net_bootNf25DelayLoop);
}
