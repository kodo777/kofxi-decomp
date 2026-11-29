#include "symbols.h"

/* task_popFreeSlot 0x156000, 64 bytes */
Ent *task_popFreeSlot(void)
{
    if (g_9b07d0 < 256)
        return g_9b07e0[g_9b07d0++];
    return 0;
}
