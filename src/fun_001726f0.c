#include "symbols.h"
extern void FUN_00172a10(int i);

typedef struct {
    char pad[0x22C];
    unsigned short a22C;
    char pad2[0x22E - 0x22E];
} Slot1726f0;

extern Slot1726f0 D_9B48C0[];

/* pad_updateSlotUnlessLocked 0x1726F0, 80 bytes */
/* desc: Updates a player's input slot from the controller unless the slot's field at 0x22C is set. */
void pad_updateSlotUnlessLocked(int i)
{
    Slot1726f0 *p = &D_9B48C0[i];
    if (p->a22C == 0) {
        FUN_00172a10(i);
    }
}
