/* NON-MATCHING best attempt: best 93.5%: saved attempt kept (code as saved builds 93.26%; declsweep 2026-12-11 declaration order swap3 gives 93.50%). Tried 2026-12-12: r=q+3 moved inside the if after the 1st call (folds to 3(s3) again, 7 regs, 90.7%); static inline helper(base,&p[i],&q[3]) used by both loops (still folds, loop2 base setup reordered, 89.6%); r as a separate induction var r=p+3, r+=9 (extra reg + addiu per iter, 87.4%). Key target facts: s3=s1+3 materialised after the 1st lb 3(s1) (not folded), beq delay slot nop, nop after 2nd jal before the loop-increment label. Untried: struct view of p, r taken through a call argument/cast that blocks folding, permuter. */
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
