#include "symbols.h"


/* pad_getSlotInputPracticeSwap 0x171BE0, 208 bytes */
/* desc: Returns the requested input word of a player's slot, flipping the side index in practice mode when the mask allows. */
unsigned int pad_getSlotInputPracticeSwap(int a, unsigned int b)
{
    PadSlot *p;

    if (g_gameMode == 8) {
        int c = g_9e9748;
        if (a != c) {
            if (!(g_415bf8 & (1 << c))) return 0;
            a ^= 1;
        }
    }
    p = &g_padSlots[a];
    switch (b) {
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
