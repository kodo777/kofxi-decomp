#include "symbols.h"
extern void FUN_00172a10(int i);


/* pad_updateSlotUnlessLocked 0x1726F0, 80 bytes */
/* desc: Updates a player's input slot from the controller unless the slot's field at 0x22C is set. */
void pad_updateSlotUnlessLocked(int i)
{
    PadSlot *p = &g_padSlots[i];
    if (p->lock == 0) {
        FUN_00172a10(i);
    }
}
