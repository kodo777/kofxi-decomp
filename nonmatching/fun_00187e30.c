/* NON-MATCHING best attempt: best 85.5%: prologue scheduling/reg allocation differs (lbu 4f0 / addiu s0 / lw id order, a0-vs-a2 shift temps, +4 bytes); tried decl order of locals, hoisting b03 into a local, statement order of p/id/flag loads */
#include "symbols.h"
#include "scene.h"

extern int versus_clampedDiff();

/* FUN_00187e30 0x187E30, 336 bytes */
void FUN_00187e30(unsigned char *a)
{
    unsigned int fl, id, m;
    Side *s;
    short *p;
    int v;
    short d;
    unsigned char b;

    fl = a[0x4f0];
    id = *(unsigned int *)(a + 0xdc);
    p = (short *)(a + 0x4a6);
    s = &g_sides[(id & 0xc) >> 2];
    m = (id & 0x30) >> 4;
    b = s->b03;

    if (!(fl & 0x80) && (g_1d4d918 & 4) && !(g_1d4d918 & 0x10100) && b == m
        && (g_gameMode != 13 || versus_clampedDiff() < 3)) {
        v = s->i3c;
        d = p[0x16];
        if (v >= 0x70) {
            d = d / 2;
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
