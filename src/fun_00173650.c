#include "symbols.h"


/* pad_checkSlotHoldTimes 0x173650, 336 bytes */
/* desc: Tests whether any or all of the masked buttons have been held for at least the given number of frames. */
int pad_checkSlotHoldTimes(int i, unsigned short a, unsigned short b, int all)
{
    unsigned short m = 0;
    PadSlot *p;
    pad_slotAccessStub();
    p = &g_padSlots[i];
    if (b <= p->holdTime[0]) m |= 0x100;
    if (b <= p->holdTime[1]) m |= 0x200;
    if (b <= p->holdTime[2]) m |= 0x400;
    if (b <= p->holdTime[3]) m |= 0x800;
    if (b <= p->holdTime[4]) m |= 0x1000;
    if (b <= p->holdTime[5]) m |= 0x2000;
    if (all) {
        if (a == (a & m)) {
            return 1;
        }
    } else if (a & m) {
        return 1;
    }
    return 0;
}
