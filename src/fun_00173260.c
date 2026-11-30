#include "symbols.h"

typedef struct {
    unsigned short flags;
    char pad[0x22E - 2];
} Slot173260;

extern Slot173260 D_9B48C0[];

/* pad_setSlotFlags 0x173260, 96 bytes */
/* desc: Sets the masked flag bits in a player's input slot. */
void pad_setSlotFlags(int i, unsigned short mask)
{
    pad_slotAccessStub();
    D_9B48C0[i].flags |= mask;
}
