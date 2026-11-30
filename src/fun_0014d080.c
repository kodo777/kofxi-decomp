#include "symbols.h"
void FUN_001b9280(int a);
#include "slot.h"

/* fun_0014d080 0x14D080, 96 bytes */
/* desc: Releases the handle of one sound slot by index and marks the slot free. */
void slots_releaseIndex(int a, int b)
{
    int i = b & 0xff;
    if (i < 17) {
        FUN_001b9280(g_slots[i].f4);
        g_slots[i].f0 = 0;
    }
}
