/* NON-MATCHING best attempt: best 99.9%: two fixes: pad_slotAccessStub gets a (not a*0x1f; the callee's a*31 was only the index CSE) and #pragma push/opt_addtogetherconstantpartsoftreeexpressions off/pop, which fixes the prologue moves and the x-load operand order (without the pragma: 3 words). Only left: prologue 'addiu s2,s1,0x1c' (tab) and 'addiu s3,s1,0x11e' (tab2) come out in swapped order. Declaring p2 before p3 swaps s2/s3 throughout the loops instead. Untried: declare r/p2/p3 in other orders, init p2/p3 after the call, or drop p3 and use s->tab2 directly in cases 3/default. Near-register-only: a permuter candidate. */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define pad_slotAccessStub FUN_001717c0_shared_h
#define side_clearStatSlot FUN_00171ad0_shared_h
#define g_padSlots g_padSlots_symbols_h
#include "symbols.h"
#undef g_padSlots
#undef pad_slotAccessStub
#undef side_clearStatSlot

typedef struct SlotPair {
    unsigned short x;
    unsigned short y;
} SlotPair;

typedef struct Slot {
    unsigned short pad[13];
    unsigned short f1a;
    SlotPair tab[64];
    unsigned short f11c;
    SlotPair tab2[64];
    unsigned short f21e;
    unsigned short pad220[2];
    unsigned short f224[4];
    unsigned short pad22c;
} Slot;

extern Slot g_padSlots[];
extern void pad_slotAccessStub(int);
extern void side_clearStatSlot(int);

/* FUN_00171810 0x171810, 672 bytes */
#pragma push
#pragma opt_addtogetherconstantpartsoftreeexpressions off
void FUN_00171810(int a, int mode)
{
    Slot *s = &g_padSlots[a];
    SlotPair *p3 = s->tab2;
    SlotPair *p2 = s->tab;
    unsigned short *r = s->f224;
    int i;
    unsigned short x, y;

    pad_slotAccessStub(a);
    switch (mode) {
    case 1:
        side_clearStatSlot(a);
        break;
    case 2:
        x = s->tab[s->f1a].x;
        y = s->tab[s->f1a].y;
        {
            SlotPair *q = s->tab;
            for (i = 0; i < 64; i++) {
                q->x = 0;
                q->y = 0;
                q++;
            }
        }
        s->f1a = 1;
        s->tab[0].x = 0x8000;
        s->tab[0].y = 0xffff;
        s->tab[1].x = x;
        s->tab[1].y = y;
        break;
    case 3:
        s->f21e = 0;
        s->f11c = 0;
        for (i = 0; i < 64; i++) {
            p3->x = 0;
            p3->y = 0;
            p3++;
        }
        break;
    case 4:
        s->f21e = 0;
        break;
    case -1:
        break;
    default:
        side_clearStatSlot(a);
        s->f1a = 0;
        for (i = 0; i < 64; i++) {
            p2->x = 0;
            p2->y = 0;
            p2++;
        }
        s->f11c = 0;
        for (i = 0; i < 64; i++) {
            p3->x = 0;
            p3->y = 0;
            p3++;
        }
        s->f21e = 0;
        r[0] = 0x100;
        r[1] = 0x200;
        r[2] = 0x400;
        r[3] = 0x800;
        break;
    }
}
#pragma pop
