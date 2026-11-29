#include "symbols.h"

/* task_pushFreeSlot 0x156040, 48 bytes */
/* desc: returns a task record to the pool stack */
void task_pushFreeSlot(Ent *e)
{
    g_9b07d0 = g_9b07d0 - 1;
    g_9b07e0[g_9b07d0] = e;
}
