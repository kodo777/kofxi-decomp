#include "symbols.h"
#include "callq.h"

/* callQueueB_clear 0x15EE00, 16 bytes */
int callQueueB_clear(void)
{
    g_callQueueB.n = 0;
    return 0;
}
