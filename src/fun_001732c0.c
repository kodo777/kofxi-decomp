#include "symbols.h"


/* pad_clearSlotFlags 0x1732c0, 112 bytes */
/* desc: Clears the masked flag bits in a player's input slot. */
void pad_clearSlotFlags(int i, unsigned short mask)
{
    pad_slotAccessStub();
    g_padSlots[i].flags &= ~mask;
}
