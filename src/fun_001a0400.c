#include "symbols.h"

/* side_clearSlot 0x1A0400, 48 bytes */
/* desc: marks one side inactive and resets its record */
void side_clearSlot(int slot)
{
    Side *p = &g_sides[slot];
    p->b0a = 0;
    side_resetRecord(slot);
}
