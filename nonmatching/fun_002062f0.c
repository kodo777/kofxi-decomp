/* NON-MATCHING best attempt: declsweep 2026-12-11: declaration order swap3 gives 93.50% (was 93.26% as saved); best 93.3%: unchanged saved attempt. Tried 2026-11-26: optsweep hint #pragma opt_rotateloops off is WRONG here (target loops are rotated; pragma unrotates them, adds b/bnezl, far worse); static inline helper(dst,src,signed char *v) for the 2nd call (r folds to 3(s3), 7 regs, 90.7%); if(p[i]==0xff) continue + r=q+3 between the calls (same fold, 7 regs, 90.7%). Target has a nop in the beq delay slot and a nop after the 2nd jal before the loop-increment label in loop1 (ours fills beq slot with addiu r). Untried: r as a function-scope pointer assigned before loop / do-while, struct view of p (idx[3] + 3x9-byte records). */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define FUN_002062c0 FUN_002062c0_shared_h
#include "symbols.h"
#undef FUN_002062c0

extern short D_9BF240[]; /* 0x9BF240 */
int FUN_002062c0(int); /* real definition is void(int); result is v0 of its callee */

/* FUN_002062f0 0x2062F0, 416 bytes */
void FUN_002062f0(int arg0)
{
    signed char *p;
    int i;
    signed char *q;
    short *base;
    signed char *r;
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
