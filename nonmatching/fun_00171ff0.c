/* NON-MATCHING best attempt: best 95.7% (was 89.0%): rewrite using PadSlot struct and static inline slotB(p,k) returning p->hist2[k].input, with #pragma opt_dead_assignments off and i0 int/k short/i1 short like matched sibling 0x171d40 (found via similar.py score 0.922); target now 488/488 bytes and 95.66%. Remaining register rotation (mode/n/ex s1/s0/s2) and prev/cur register order; decl/assignment order variants tried no further gain. */
#include "symbols.h"

static inline unsigned short slotB(PadSlot *p, unsigned short k)
{
    return p->hist2[k].input;
}
/* FUN_00171ff0 0x171FF0, 496 bytes */
#pragma push
#pragma opt_dead_assignments off
unsigned short FUN_00171ff0(int pl, int mode, int n)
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
    i0 = (p->head2 - n + 64) % 64;
    k = (unsigned short)i0;
    i1 = (k + 63) % 64;
    prev = slotB(p, i1);
    cur = slotB(p, k);
    prs = cur & (prev ^ cur);
    rel = prev & (prev ^ cur);
    acc = 0;
    i = 0;
    do {
        int t = (p->head2 - (n + i) + 64) % 64;
        int j0 = (unsigned short)t;
        unsigned short j1 = (j0 + 63) % 64;
        unsigned short c = slotB(p, j0);
        unsigned short q = slotB(p, j1);
        unsigned short pr = c & (q ^ c);
        if (i == 0 && pr == 0)
            break;
        acc |= pr;
        i++;
    } while (i < 2);
    switch (mode) {
    case 0: return cur;
    case 1: return prev;
    case 2: return rel;
    case 3: return prs;
    case 4: return 0;
    case 5: return p->count;
    case 6: return 0;
    case 7: return ex;
    case 8: return acc;
    }
    return 0;
}
#pragma pop
