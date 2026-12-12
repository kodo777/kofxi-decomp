/* NON-MATCHING best attempt: best 93.5% (saved ptr-loop, declsweep swap2): parked 2026-12-12, 3 attempts, all 86.7%: index loop g_415be1[i] i=5..11 with #pragma opt_unroll_loops off (without b local the sb nop matched, but b+33/b+45 lose s0); same with b local in s0 (nop gone); g_415bc0[33+i] (still folds base+5, sb 0x21(a1)). Colouring rule: the remaining difference is creation order, not register choice. The target creates q (unfolded g_415be1 base in v0, then +5) and t before the hoisted invariants g_9bec80/0xFF (v1). Ours creates the g_9bec80 load first and folds q's +5 into the address constant, so the loop-invariant hoist order breaks step 1 (creation order). The unfold suggests q is a pointer value that is not a link-time constant. Untried: q via a non-constant pointer (struct field / function-returned base), char/short induction, permuter */
#include "symbols.h"

extern unsigned char g_415bc0[];
extern unsigned char g_415be1[];
extern char s_35c4f0[];
extern char s_35c518[];
extern char s_35c528[];
extern unsigned short s_35c530[];
void FUN_00127120(void *dst, void *src, int n);

#pragma push
#pragma opt_unroll_loops off
/* FUN_0013b290 0x13B290, 208 bytes */
void FUN_0013b290(void)
{
    unsigned char *b = g_415bc0;
    unsigned int i;

    FUN_00127120(b, s_35c4f0, 33);
    menu_shuffleBytes(b, 33);
    FUN_00127120(g_415be1, s_35c518, 12);
    for (i = 5; i < 12; i++) {
        if (!(g_9bec80 & s_35c530[i])) {
            g_415bc0[33 + i] = 0xFF;
        }
    }
    menu_shuffleBytes(b + 33, 12);
    FUN_00127120(b + 45, s_35c528, 2);
}
#pragma pop
