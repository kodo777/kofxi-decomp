#include "symbols.h"


static inline unsigned short slotA(PadSlot *p, unsigned short k)
{
    return p->hist[k].input;
}

/* pad_getSlotHistoryInput 0x171D40, 512 bytes */
#pragma push
#pragma opt_dead_assignments off
/* desc: Returns the requested input kind (held, pressed, released and so on) from a slot's history a given number of entries back. */
unsigned short pad_getSlotHistoryInput(int pl, int mode, int n)
{
    volatile unsigned short extra[12];
    PadSlot *p;
    int i;
    unsigned short cur, prev;
    int i0;
    int k;
    unsigned short i1;
    unsigned short acc;
    unsigned short rel;
    unsigned short prs;
    unsigned short ex = extra[5];

    pad_slotAccessStub();
    p = &g_padSlots[pl];
    i0 = (p->head - n + 64) % 64;
    k = (unsigned short)i0;
    i1 = (k + 63) % 64;
    prev = slotA(p, i1);
    cur = slotA(p, k);
    prs = cur & (prev ^ cur);
    rel = prev & (prev ^ cur);
    acc = 0;
    for (i = 0; i < 2; i++) {
        int t = (p->head2 - (n + i) + 64) % 64;
        int j0 = (unsigned short)t;
        unsigned short j1 = (j0 + 63) % 64;
        unsigned short c = slotA(p, j0);
        unsigned short q = slotA(p, j1);
        unsigned short pr = c & (q ^ c);
        if (i == 0 && pr == 0)
            break;
        acc |= pr;
    }
    switch (mode) {
    case 0: return prev;
    case 1: return cur;
    case 2: return prs;
    case 3: return rel;
    case 4: return 0;
    case 5: return 0;
    case 6: return p->hist[(unsigned short)i0].frames;
    case 7: return ex;
    case 8: return acc;
    }
    return 0;
}
#pragma pop
