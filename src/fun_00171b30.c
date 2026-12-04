#include "symbols.h"


/* pad_getSlotInput 0x171B30, 176 bytes */
/* desc: Returns the input word of the requested kind from a player's input slot. */
unsigned short pad_getSlotInput(int i, unsigned int k)
{
    PadSlot *p;
    pad_slotAccessStub();
    p = &g_padSlots[i];
    switch (k) {
    case 0: return p->prev;
    case 1: return p->cur;
    case 2: return p->press;
    case 3: return p->rel;
    case 4: return p->flags;
    case 7: return p->held;
    case 8: return p->kind8;
    }
    return 0;
}
