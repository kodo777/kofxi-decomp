/* NON-MATCHING best attempt: best 94.7% (unchanged; this run 93.3-94.7%): Actor* view (id/koDizzyCrushBits) same 94.7%. Assigning s = &g_sides[(id&0xc)>>2] BEFORE p = a+0x4a6 fixes colouring (s0=p, s1=s) and puts lbu 4f0 first as in target, but then m: inlined m sinks andi/srl 0x30 next to bne (93.5%); m local after s hoists lw dc above lbu 4f0 and orders andi 0xc/0x30 before andi 0x80, i in a3 not a0 (93.3%). Rule part broken: tie/source-order among the ready dc/4f0 loads and the i/m chains (rule 3 height vs statement order), not alias. Next: s-before-p with m local placed after p or after b, or i local + s-before-p; pragmas opt_common_subs off untried [2026-12-13: versus_clampedDiff(i): the original passes i in a0 (passthrough census), 94.7 -> 96.8%] */
/* Body below: the 94.7% Actor* variant (p before s); the s-before-p variants are described above. */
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

    p = (short *)((char *)a + 0x4a6);
    i = (a->id & 0xc) >> 2;
    m = (a->id & 0x30) >> 4;
    s = &g_sides[i];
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
