/* NON-MATCHING best attempt: best 94.7%: register-only + lbu 4f0 placement; unchanged by swapping Side* /short* declaration order; worse: bitfield struct view of +0xdc (90.0%, dsll32/dsrl32 + lbu), fl = a[0x4f0] & 0x80 as uchar local (93.5%, extra andi 0xff). Target: s0=p, s1=s, i in a0, m in a3, lbu 4f0 first. Next: permuter, no_branch_likely / opt_common_subs off pragmas */
#include "symbols.h"
#include "scene.h"

extern int versus_clampedDiff();

/* FUN_00187e30 0x187E30, 336 bytes */
void FUN_00187e30(unsigned char *a)
{
    short *p;
    Side *s;
    int v;
    short d;
    unsigned int i, m, b;
    unsigned char fl;

    fl = a[0x4f0];
    p = (short *)(a + 0x4a6);
    i = (*(unsigned int *)(a + 0xdc) & 0xc) >> 2;
    m = (*(unsigned int *)(a + 0xdc) & 0x30) >> 4;
    s = &g_sides[i];
    b = s->b03;

    if (!(fl & 0x80) && (g_1d4d918 & 4) && !(g_1d4d918 & 0x10100) && b == m
        && (g_gameMode != 13 || versus_clampedDiff() < 3)) {
        v = s->i3c;
        if (v >= 0x70) {
            d = p[0x16] / 2;
        } else {
            d = p[0x16];
        }
        if (v < 0xe0) {
            if (--p[0x14] < 0) {
                p[0x14] = p[0x15];
                s->i3c += d;
                if (s->i3c > 0xe0) {
                    s->i3c = 0xe0;
                }
            }
        }
    }
}
