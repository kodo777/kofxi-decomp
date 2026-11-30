#include "symbols.h"

typedef struct {
    unsigned short flags;
    char pad[0x22E - 2];
} Slot1732c0;

extern Slot1732c0 D_9B48C0[];

/* pad_clearSlotFlags 0x1732c0, 112 bytes */
/* desc: Clears the masked flag bits in a player's input slot. */
void pad_clearSlotFlags(int i, unsigned short mask)
{
    pad_slotAccessStub();
    D_9B48C0[i].flags &= ~mask;
}
