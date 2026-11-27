/* NON-MATCHING best attempt: best 93.2%: unchanged by fl=a[0x4f0] local read first, by dropping the id local (two direct *(a+0xdc) reads), identical diff each time; #pragma opt_propagation off worse (lbu 4f0 moves after addiu s0, extra lui/addiu g_sides). Target order lbu 4f0, addiu s0, lw dc; ours lw dc, addiu s0, lbu 4f0 with i/m regs swapped (i in a0 / m a3 in target). Next: no_branch_likely / opt_common_subs off pragmas, permuter (register-only diff) */
#include "symbols.h"
#include "scene.h"

extern int versus_clampedDiff();

/* FUN_00187e30 0x187E30, 336 bytes */
void FUN_00187e30(unsigned char *a)
{
    Side *s;
    short *p;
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
