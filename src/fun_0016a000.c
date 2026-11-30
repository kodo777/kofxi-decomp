#include "symbols.h"

/* FUN_0016a000 0x16A000, 80 bytes */
int FUN_0016a000(int a)
{
    if (pad_checkSlotMotion(actor_getPadSlot(*(int *)(a + 0xdc)), 0x30) != 0) {
        *(int *)(a + 0x498) |= 2;
    }
    return -1;
}
