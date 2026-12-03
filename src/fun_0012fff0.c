#include "symbols.h"

/* actor_resetDrawQueueCount 0x12FFF0, 16 bytes */
/* desc: Zeroes a draw queue global when the actor draw queue is flushed. */
void actor_resetDrawQueueCount(void)
{
    g_415598 = 0;
}
