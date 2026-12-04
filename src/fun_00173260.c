#include "symbols.h"


/* pad_setSlotFlags 0x173260, 96 bytes */
/* desc: Sets the masked flag bits in a player's input slot. */
void pad_setSlotFlags(int i, unsigned short mask)
{
    pad_slotAccessStub();
    g_padSlots[i].flags |= mask;
}
