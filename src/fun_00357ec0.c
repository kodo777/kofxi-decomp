#include "symbols.h"

/* unlock_queueFlag 0x357EC0, 64 bytes */
/* desc: adds an unlock flag to the pending mask unless it is already unlocked */
void unlock_queueFlag(unsigned short a)
{
    if (!(g_9bec80 & a)) {
        g_9e9718 |= a;
    }
}
