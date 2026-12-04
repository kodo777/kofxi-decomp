#include "symbols.h"


/* pad_clearUnflaggedHoldTimes 0x1731C0, 160 bytes */
/* desc: Zeroes each of a slot's six button hold counters whose keep flag (0x100 to 0x2000) is not set. */
void pad_clearUnflaggedHoldTimes(int i)
{
    PadSlot *p = &g_padSlots[i];
    if (!(p->cur & 0x100)) {
        p->holdTime[0] = 0;
    }
    if (!(p->cur & 0x200)) {
        p->holdTime[1] = 0;
    }
    if (!(p->cur & 0x400)) {
        p->holdTime[2] = 0;
    }
    if (!(p->cur & 0x800)) {
        p->holdTime[3] = 0;
    }
    if (!(p->cur & 0x1000)) {
        p->holdTime[4] = 0;
    }
    if (!(p->cur & 0x2000)) {
        p->holdTime[5] = 0;
    }
}
