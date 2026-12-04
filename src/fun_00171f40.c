#include "symbols.h"


/* pad_getLastSlotDirection 0x171F40, 176 bytes */
/* desc: Returns the most recent nonzero low (direction) byte found in a slot's input history, or 0. */
unsigned short pad_getLastSlotDirection(int i)
{
    PadSlot *p;
    unsigned short n;
    int v;
    int z;

    pad_slotAccessStub();
    p = &g_padSlots[i];
    for (n = 0; n < 64; n++) {
        v = *(unsigned char *)&p->hist[(unsigned short)((p->head - n + 64) % 64)].input;
        z = (v != 0) ^ 1;
        if (z)
            continue;
        return v;
    }
    return 0;
}
