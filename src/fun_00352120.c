#include "symbols.h"
extern void FUN_002099d0(void (*fn)(void));

/* net_bootNf25DelayLoop 0x352120, 48 bytes */
/* desc: waits out the delay before launching NF25_CD.ELF */
void net_bootNf25DelayLoop(void)
{
    if (net_tickBootDelay() != 0) {
        FUN_002099d0(net_bootNf25Exit);
    }
}
