/* NON-MATCHING best attempt: best 82.4%: the 0xa0/0xb0 sq slots are spilled CSE temps, not user vars: no cnt/end locals, write (hi - lo) twice and base + hi + *tp*2 (lo/hi u16 locals) -> sq spills, no dsll32; j declared before k fixes s1/s2; 'if (c != 0) 1651b0 else 164ea0' fixes call order; unsigned off drops andi. Left: target computes both temps eagerly before the j<cnt branch and spills user var base (sw@0xc0) before them; ours computes them lazily inside the if (base sq'd, slots swapped), and the e==0xffff path uses beq+separate hit=0 instead of beql s7++. Untried: early-return/goto loop shapes to get the hoist, permuter */
#include "symbols.h"

extern unsigned short *FUN_0018da50(unsigned short);
extern int FUN_00164ea0(void *, unsigned short);
extern int FUN_001651b0(void *, unsigned short);

/* FUN_00164c60 0x164C60, 576 bytes */
int FUN_00164c60(unsigned char *a, unsigned short b, int c)
{
    int j = *(unsigned short *)(a + 0xec) + 0x50;
    int k = b + 0x50;
    unsigned short *p;
    unsigned char *base;
    unsigned char *s0;
    unsigned short lo, hi;
    int t[3];
    int i;
    int *tp;

    p = FUN_0018da50(*(unsigned short *)(a + 0xea));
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
    if (j < hi - lo) {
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
            if (!(*tp < hi - lo)) {
                return 0x8000;
            }
            q = (unsigned short *)(base + *(unsigned short *)(base + hi + *tp * 2));
            for (;;) {
                unsigned short e = q[0];
                unsigned short arg;
                int hit = 0;
                if (e == 0xffff) break;
                arg = q[1];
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
                    if (c != 0) r = FUN_001651b0(a, arg);
                    else r = FUN_00164ea0(a, arg);
                    r &= 0xffff;
                    if (r != 0) return r;
                }
            }
        }
    }
    return 0;
}
