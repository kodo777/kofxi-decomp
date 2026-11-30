#include "symbols.h"
extern void pad_feedSlotCommand(int a, int b, int c, int d);

/* com_applyInput 0x13CEE0, 80 bytes */
/* desc: Sends the pending virtual input words to the player's input slot if either is non-zero. */
void com_applyInput(unsigned char *a)
{
    if (*(volatile unsigned short *)(a + 0x248) != 0 || *(volatile unsigned short *)(a + 0x24a) != 0) {
        pad_feedSlotCommand(actor_getPadSlot(*(int *)(a + 0xdc)), *(unsigned short *)(a + 0x24a), *(unsigned short *)(a + 0x248), 1);
    }
}
