/* NON-MATCHING best attempt: best 93.2% (same size, body matches): only prologue reg alloc/scheduling differs (ours lw dc+addiu s0 before lbu 4f0; id in a3 not a2, index in a2 not a0, b03 in a1 not a2, g_1d4d918 in a0 not a1). Gains: b03/m as unsigned int locals (drops andi 0xff), index i as own local before m, if (v >= 0x70) d = p[0x16]/2; else d = p[0x16]; (ternary/v<0x70 order invert the branch). Next: fl local for a[0x4f0] in new code, decl order of i/m/b/id, int vs unsigned for i */
#include "symbols.h"
#include "scene.h"

extern int versus_clampedDiff();

/* FUN_00187e30 0x187E30, 336 bytes */
void FUN_00187e30(unsigned char *a)
{
    unsigned int id;
    Side *s;
    short *p;
    int v;
    short d;
    unsigned int i, m, b;

    p = (short *)(a + 0x4a6);
    id = *(unsigned int *)(a + 0xdc);
    i = (id & 0xc) >> 2;
    m = (id & 0x30) >> 4;
    s = &g_sides[i];
    b = s->b03;

    if (!(a[0x4f0] & 0x80) && (g_1d4d918 & 4) && !(g_1d4d918 & 0x10100) && b == m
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
