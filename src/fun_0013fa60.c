#include "symbols.h"
extern void pad_feedSlotCommand(int a, int b, int c, int d);

/* com_startStanceOp 0x13FA60, 144 bytes */
/* desc: Script op setup that resets the op timers and, for higher operands, holds input 6. */
void com_startStanceOp(int n, char *o)
{
    int r;
    if (*(int *)(o + 0x214) != 0) {
        *(short *)(o + 0x20c) = 1;
        *(int *)(o + 0x214) = 0;
        *(int *)(o + 0x238) = 0;
        *(int *)(o + 0x220) = 0;
        *(short *)(o + 0x22a) = *(short *)(o + 0x228);
        *(short *)(o + 0x228) = 0;
    }
    r = actor_getPadSlot(*(int *)(o + 0xdc));
    if (n / 5 != 0) {
        pad_feedSlotCommand(r, 6, 0, 1);
    }
}
