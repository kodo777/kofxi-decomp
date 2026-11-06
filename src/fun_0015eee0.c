#include "symbols.h"
#include "callq.h"

/* callQueueA_clear 0x15EEE0, 16 bytes */
int callQueueA_clear(void)
{
    g_callQueueA.n = 0;
    return 0;
}
