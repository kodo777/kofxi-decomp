#include "symbols.h"

typedef struct {
    short a0, a2, a4, a6, a8, aA, aC, aE, a10, a12, a14, a16, a18;
    char pad[0x22E - 0x1A];
} Slot171ad0;

extern Slot171ad0 D_9B48C0[];

/* side_clearStatSlot 0x171AD0, 96 bytes */
/* desc: zeroes one stats record; called by side_clearStats */
void side_clearStatSlot(int i)
{
    Slot171ad0 *p = &D_9B48C0[i];
    p->a0 = 0;
    p->a2 = 0;
    p->a4 = 0;
    p->a6 = 0;
    p->a8 = 0;
    p->aA = 0;
    p->aE = 0;
    p->a10 = 0;
    p->a12 = 0;
    p->a14 = 0;
    p->a16 = 0;
    p->a18 = 0;
}
