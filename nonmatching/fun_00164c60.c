/* NON-MATCHING best attempt: best 98.7%: no gain, same 8 words, all spill slots (base sw/lw @0xc0 in target, sq/lq in ours; n/tbl slots 0xa0/0xb0 swapped). Tried via explain: base volatile with t[4] (base lands at 0xdc, t at 0xc0, 29 words); base[4] plain with t[3] (scalarised, same 8 words); volatile base[4] with t[3] (gives sw/lw at 0xc0, but other registers and reload placement move, n/tbl still swapped, 19 words); int base = unsigned expr and unsigned base = int expr, one definition (same 8 words); base assigned in both if/else arms (still lq, 4 extra words). LOG 2026-12-25 FUN_0031a090 lever 1 (signedness conversion keeps the variable, sw spill) did not carry over here. Untried: static inline helper returning the table base, opt_propagation off, base declared first among the locals */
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
    unsigned base;
    unsigned char *s0;
    unsigned short lo, hi;
    unsigned short *tbl;
    int n;
    int t[3];
    int i;
    int *tp;

    p = actor_getCharAnimAttrTable(*(unsigned short *)(a + 0xea));
    {
        int off = p[a[0xf7]];
        if (off == 0xffff) {
            off = p[0];
        }
        base = (int)p + off;
    }
    lo = ((unsigned short *)base)[0];
    hi = ((unsigned short *)base)[1];
    s0 = (unsigned char *)(base + lo);
    n = hi - lo;
    tbl = (unsigned short *)(base + hi);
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
            q = (unsigned short *)(base + tbl[*tp]);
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
