/* NON-MATCHING best attempt: best 98.7%: 'n <= j' (slt at) and 'for (i = 0, tp = t; ...)' (addiu s8 order) fixed 3 words; 8 words left, all spill slots: p/base spilled sw/lw @0xc0 in target but sq/lq in ours (x3), n/tbl slots swapped (target n@0xa0 tbl@0xb0; 5 words). No effect: base as int, as unsigned int, or dropped (p advanced in place); tbl as unsigned short *. Worse (explain): base as int[1] with t[4] (still spilled sq, 143 words); volatile base (17+ words, real memory local lands after t at 0xdc, so 0xc0 is a spill slot, not a local). Untried: find what makes b198 choose a 4-byte spill (sw) over sq, n as unsigned/unsigned short, permuter on spill slots only */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_getCancelCondition FUN_00164ea0_shared_h
#define actor_getSlotCancelCondition FUN_001651b0_shared_h
#include "symbols.h"
#undef actor_getCancelCondition
#undef actor_getSlotCancelCondition

extern unsigned short *actor_getCharAnimAttrTable(unsigned short);
extern int actor_getCancelCondition(void *, unsigned short);
extern int actor_getSlotCancelCondition(void *, unsigned short);

/* FUN_00164c60 0x164C60, 576 bytes */
unsigned short FUN_00164c60(unsigned char *a, unsigned short b, int c)
{
    int j = *(unsigned short *)(a + 0xec) + 0x50;
    int k = b + 0x50;
    unsigned short *p;
    unsigned char *s0;
    unsigned short lo, hi;
    unsigned short *tbl;
    int n;
    int t[3];
    int i;
    int *tp;

    p = actor_getCharAnimAttrTable(*(unsigned short *)(a + 0xea));
    {
        unsigned off = p[a[0xf7]];
        if (off == 0xffff) {
            off = p[0];
        }
        p = (unsigned short *)((unsigned char *)p + off);
    }
    lo = p[0];
    hi = p[1];
    s0 = (unsigned char *)p + lo;
    n = hi - lo;
    tbl = (unsigned short *)((unsigned char *)p + hi);
    if (n <= j) {
        return 0;
    }
    {
        unsigned char v = s0[j];
        t[0] = ((v >> 4) & 0xf) + 0x40;
        t[1] = ((v >> 4) & 0xf) * 4;
        if (v & 2) t[1] += 1;
        if (v & 4) t[1] += 2;
        if (v & 8) t[1] += 3;
        t[2] = j;
        for (i = 0, tp = t; i < 3; i++, tp++) {
            unsigned short *q;
            if (!(*tp < n)) {
                return 0x8000;
            }
            q = (unsigned short *)((unsigned char *)p + tbl[*tp]);
            for (;;) {
                unsigned short e = q[0];
                unsigned short arg;
                int hit;
                if (e == 0xffff) break;
                arg = q[1];
                hit = 0;
                q += 2;
                if (e < 0x51) {
                    unsigned char x = s0[e];
                    unsigned char y = s0[k];
                    if ((x & 0xf0) == (y & 0xf0) && (x & 0xf & y) && j != k) {
                        hit = 1;
                    }
                }
                if (e == k) hit = 1;
                if (hit) {
                    int r;
                    if (c != 0) r = actor_getSlotCancelCondition(a, arg);
                    else r = actor_getCancelCondition(a, arg);
                    r &= 0xffff;
                    if (r != 0) return r;
                }
            }
        }
    }
    return 0;
}
