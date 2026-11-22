/* NON-MATCHING best attempt: best 93.3%: compare is p[i] != 0xff (li v0,255, not -1); r=q+3 at loop top (before the if) gives the target's 8 saved regs, but CW puts r in the beq delay slot and folds the first call's q[3] onto r (target: lb 3(s1), addiu s3,s1,3 scheduled after the first call's a1/a0 setup, inside the if). r inside the if folds back to 7 regs. Loop2 first call: ours schedules addu a1 into jal delay slot, target puts addiu t0 there; no change from a temp for a1, from g_39a240[i]/g_39a248[i*3] indexing (worse, 90%), or from short* base (D_9BF240 as short[], arg0<<9, +0x100: same code, 93.3%). */
#include "symbols.h"

extern short D_9BF240[]; /* 0x9BF240 */
int FUN_002062c0(int); /* real definition is void(int); result is v0 of its callee */

/* FUN_002062f0 0x2062F0, 416 bytes */
void FUN_002062f0(int arg0)
{
    signed char *p;
    int i;
    signed char *q;
    signed char *r;
    short *base;
    short *base2;
    signed char *a;
    signed char *b;

    if (FUN_002062c0(arg0)) {
        p = g_39a2a0[arg0];
        if (p) {
            base = D_9BF240 + (arg0 << 9);
            base2 = base + 0x100;
            q = p;
            for (i = 0; i < 3; i++, q += 9) {
                r = q + 3;
                if (p[i] != 0xff) {
                    FUN_00206190(base, base + (p[i] << 4), q[3], q[3] + 1, q[3] + 2);
                    FUN_00206190(base2, base + ((p[i] << 4) + 0x100), *r, *r + 1, *r + 2);
                }
            }
        }
        base = D_9BF240 + (arg0 << 9);
        a = g_39a240;
        b = g_39a248;
        base2 = base + 0x100;
        for (i = 0; i < 4; i++, a++, b += 3) {
            FUN_00206190(base, base + (*a << 4), *b, *b + 1, *b + 2);
            FUN_00206190(base2, base + ((*a << 4) + 0x100), *b, *b + 1, *b + 2);
        }
    }
}
