#include "symbols.h"

/* actor_getPadSlot 0x171AB0, 32 bytes */
/* desc: Converts an actor id to the pad slot index passed to pad_getSlotInput. */
int actor_getPadSlot(int a)
{
    int r = a & 3;
    if (a & 0x200) {
        r += 4;
    }
    return r;
}
