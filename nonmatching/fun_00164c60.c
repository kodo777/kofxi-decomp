/* NON-MATCHING best attempt: best 97.2%: early return 'if (j >= n) return 0' with locals n=hi-lo, tbl=base+hi computed before it, and hit=0 after the 0xffff break test (82.8 -> 97.2: target's eager spills and beql s7++ now right). Left: base spilled sw/lw @0xc0 in target but sq/lq in ours; n/tbl spill slots swapped (target n@0xa0 tbl@0xb0; swapping their declaration order changed nothing); target 'slt at' for j>=n where ours uses v0; addiu s8,sp,0xd0 scheduled 2 words later in target. Tried and worse: hi-lo/base+hi inline (CSE temps) 86.6%. Untried: base as int/unsigned (sw spill), n as unsigned short/unsigned, permuter (near-miss register/spill only) */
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
    unsigned char *base;
    unsigned char *s0;
    unsigned short lo, hi;
    unsigned char *tbl;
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
        base = (unsigned char *)p + off;
    }
    lo = *(unsigned short *)base;
    hi = *(unsigned short *)(base + 2);
    s0 = base + lo;
    n = hi - lo;
    tbl = base + hi;
    if (j >= n) {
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
        tp = t;
        for (i = 0; i < 3; i++, tp++) {
            unsigned short *q;
            if (!(*tp < n)) {
                return 0x8000;
            }
            q = (unsigned short *)(base + *(unsigned short *)(tbl + *tp * 2));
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
