#include "symbols.h"

extern void FUN_002099d0(void (*fn)(void));

/* fun_00350dc0 0x350DC0, 80 bytes */
/* desc: counts frames of a net exchange and switches to the abort state after 1800 */
void net_tickTimeout(void)
{
    g_1de4310++;
    if (g_1de4310 >= 1800) {
        FUN_002099d0(net_timeoutAbortExit);
    }
}
