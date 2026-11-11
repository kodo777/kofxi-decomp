/* NON-MATCHING best attempt: best ~85% (unmeasured): loop1 target keeps q (s1) and r=q+3 (s3) separate with 8 saved regs, we fold into one induction pointer (7 regs); loop2 call arg a1 scheduled before jal, reg alloc differs. Tried pointer-increment loops, r temp before/after first call, decl order. */
#include "symbols.h"

extern char D_9BF240[]; /* 0x9BF240 */
int FUN_002062c0(int); /* real definition is void(int); result is v0 of its callee */

/* FUN_002062f0 0x2062F0, 416 bytes */
void FUN_002062f0(int arg0)
{
    signed char *p;
    int i;
    signed char *q;
    signed char *r;
    char *base;
    char *base2;
    signed char *a;
    signed char *b;

    if (FUN_002062c0(arg0)) {
        p = g_39a2a0[arg0];
        if (p) {
            base = D_9BF240 + (arg0 << 10);
            base2 = base + 0x200;
            q = p;
            for (i = 0; i < 3; i++, q += 9) {
                if (p[i] != -1) {
                    FUN_00206190(base, base + (p[i] << 5), q[3], q[3] + 1, q[3] + 2);
                    r = q + 3;
                    FUN_00206190(base2, base + (((p[i] << 4) + 0x100) << 1), *r, *r + 1, *r + 2);
                }
            }
        }
        base = D_9BF240 + (arg0 << 10);
        a = g_39a240;
        b = g_39a248;
        base2 = base + 0x200;
        for (i = 0; i < 4; i++, a++, b += 3) {
            FUN_00206190(base, base + (*a << 5), *b, *b + 1, *b + 2);
            FUN_00206190(base2, base + (((*a << 4) + 0x100) << 1), *b, *b + 1, *b + 2);
        }
    }
}
