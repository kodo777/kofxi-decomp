#include "symbols.h"


/* side_clearStatSlot 0x171AD0, 96 bytes */
/* desc: zeroes one stats record; called by side_clearStats */
void side_clearStatSlot(int i)
{
    PadSlot *p = &g_padSlots[i];
    p->flags = 0;
    p->prev = 0;
    p->cur = 0;
    p->press = 0;
    p->rel = 0;
    p->held = 0;
    p->holdTime[0] = 0;
    p->holdTime[1] = 0;
    p->holdTime[2] = 0;
    p->holdTime[3] = 0;
    p->holdTime[4] = 0;
    p->holdTime[5] = 0;
}
