/* NON-MATCHING best attempt: best 98.8%: with versus_clampedDiff(i) real arg, order i=(id&0xc)>>2; s=&g_sides[i]; p=a+0x4a6; m=(id&0x30)>>4 fixes s0=p/s1=s and all instruction order (96.8 -> 98.8%). Left: pure colouring, target g_sides base in a1 and a->id in a2, ours swapped (a2/a1). Tried: id local (same 98.8%). Next: permuter (register-only), or m before s after i, decl order of i/m/b, pragma opt_common_subs off */
/* Body below: 98.8% (2026-12-13): i, s, p, m order with the real versus_clampedDiff(i) argument; only a1/a2 colouring of g_sides base vs a->id differs. */
#include "symbols.h"
#include "scene.h"
#include "actor.h"

extern int versus_clampedDiff(int a);

/* FUN_00187e30 0x187E30, 336 bytes */
void FUN_00187e30(Actor *a)
{
    short *p;
    Side *s;
    int v;
    short d;
    unsigned int i, m, b;

    i = (a->id & 0xc) >> 2;
    s = &g_sides[i];
    p = (short *)((char *)a + 0x4a6);
    m = (a->id & 0x30) >> 4;
    b = s->b03;

    if (!(a->koDizzyCrushBits & 0x80) && (g_1d4d918 & 4) && !(g_1d4d918 & 0x10100) && b == m
        && (g_gameMode != 13 || versus_clampedDiff(i) < 3)) {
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
