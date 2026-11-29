#include "symbols.h"

/* task_popFreeSlot 0x156000, 64 bytes */
/* desc: takes the next free task record from the pool stack; used by task_create */
Ent *task_popFreeSlot(void)
{
    if (g_9b07d0 < 256)
        return g_9b07e0[g_9b07d0++];
    return 0;
}
