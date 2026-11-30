#include "symbols.h"

/* actor_checkHyperJumpInput 0x16A000, 80 bytes */
/* desc: Sets flags498 bit 2, which selects the afterimage jump, when the pad slot has entered motion 0x30. */
int actor_checkHyperJumpInput(int a)
{
    if (pad_checkSlotMotion(actor_getPadSlot(*(int *)(a + 0xdc)), 0x30) != 0) {
        *(int *)(a + 0x498) |= 2;
    }
    return -1;
}
