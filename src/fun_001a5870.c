#include "symbols.h"

/* pool_clearSlotTables 0x1A5870, 96 bytes */
/* desc: clears the two 20-entry tables and the count that go with the slot pool */
void pool_clearSlotTables(int arg0, void *arg1)
{
    int i;

    g_9eb7f8 = 0;
    for (i = 0; i < 20; i++) {
        g_9eb850[i] = 0;
        g_9eb800[i] = 0;
    }
}
