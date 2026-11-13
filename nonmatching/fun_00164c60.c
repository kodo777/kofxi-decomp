/* NON-MATCHING best attempt: best 80.8%: stack uses 128-bit slots (sq cnt@0xa0,end@0xb0, base spilled as sw@0xc0, t[3]@0xd0). Ours adds dsll32/dsra32 on int->__int128 conversions, puts cnt@0xb0/end@0xa0 and stores base with sq, swaps s1/s2 (k vs j). Tried __int128 locals in both decl orders, struct frame (76.5%, frame 0xf0), int base, unsigned conversions (dsrl32). Untried: permuter, asm-free u_long128 typedef shapes */
#include "symbols.h"

extern unsigned short *FUN_0018da50(unsigned short);
extern int FUN_00164ea0(void *, unsigned short);
extern int FUN_001651b0(void *, unsigned short);

/* FUN_00164c60 0x164C60, 576 bytes */
int FUN_00164c60(unsigned char *a, unsigned short b, int c)
{
    int k = b + 0x50;
    int j = *(unsigned short *)(a + 0xec) + 0x50;
    unsigned short *p;
    int base;
    unsigned char *s0;
    unsigned short lo, hi;
    __int128 cnt;
    __int128 end;
    int t[3];
    int i;
    int *tp;

    p = FUN_0018da50(*(unsigned short *)(a + 0xea));
    {
        unsigned off = p[a[0xf7]];
        if (off == 0xffff) {
            off = p[0];
        }
        base = (int)p + off;
    }
    lo = *(unsigned short *)base;
    hi = *(unsigned short *)(base + 2);
    s0 = (unsigned char *)(base + lo);
    cnt = hi - lo;
    end = base + hi;
    if (j < cnt) {
        unsigned char v = s0[j];
        t[0] = ((v >> 4) & 0xf) + 0x40;
        t[1] = ((v >> 4) & 0xf) * 4;
        if (v & 2) t[1] += 1;
        if (v & 4) t[1] += 2;
        if (v & 8) t[1] += 3;
        t[2] = j;
        tp = t;
        for (i = 0; ; i++, tp++) {
            unsigned short *q;
            if (!(*tp < cnt)) {
                return 0x8000;
            }
            q = (unsigned short *)(base + *(unsigned short *)((int)end + *tp * 2));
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
                    if (c == 0) r = FUN_00164ea0(a, arg);
                    else r = FUN_001651b0(a, arg);
                    r &= 0xffff;
                    if (r != 0) return r;
                }
            }
            if (i + 1 >= 3) break;
        }
    }
    return 0;
}
