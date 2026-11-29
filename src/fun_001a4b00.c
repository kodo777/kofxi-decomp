#include "symbols.h"

/* pool_resetSlots9eb900 0x1A4B00, 128 bytes */
/* desc: clears the slot pool at g_9eb900 and sets up its initial head block */
void pool_resetSlots9eb900(void)
{
    int *p;

    FUN_001272d8(g_9eb900, 0, 8000);
    FUN_001272d8(g_9eb8a0, 0, 80);
    p = pool_allocSlot9eb900();
    g_9eb8f0 = p;
    p[0] = 0;
    p[1] = 0;
    p[2] = (int)g_9ed840;
    p[3] = 1;
    p[4] = 0x01200000;
    pool_clearSlotTables(1, g_9ed840);
}
