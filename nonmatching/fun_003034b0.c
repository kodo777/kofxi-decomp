/* NON-MATCHING best attempt: best 99.6%: only prologue arg-move order differs (target a2->s0, a0->s2, a1->s1; ours param order). Breaks E-rule 'tie keeps source order': moves tie on class, c has the least height yet goes first, so height/uncovered successors do not explain it; #pragma scheduling off gives identical output, so the order seems fixed before scheduling. 2026-12-11 failed (99.6%): local copies pc,pa,pb; static inline set3(c,a,b); scheduling off; a,b as void*; comma form *c=(*a=..,*b=..,expr); opt_common_subs off worse. Untried: g float[3] view, dummy 4th param, struct pointers */
/* NON-MATCHING best attempt: best 99.6%: only the prologue arg-move order differs (target a2->s0, a0->s2, a1->s1; ours a0,a1,a2 = param order). Breaks the E-rule "tie keeps source order": the three moves are equal class and tie, and the target picks c first though c's chain (store *c last) has the LEAST height, so neither height nor uncovered-successors explains it; the order appears to be fixed before scheduling (#pragma scheduling off gives identical output). Failed 2026-11-26: opt_propagation off, void *c, register float *c, K&R with c first, two-store *c. Failed 2026-12-11 (all 99.6% unless noted): local copies pc,pa,pb (propagated away), static inline set3(c,a,b), opt_common_subs off (worse), scheduling off (identical), a,b as void * with casts, comma form *c = (*a=..., *b=..., expr). Untried: g_9e9790..98 as float[3] view, 4th dummy param, a,b,c as struct pointers, a caller-side inline origin. */
#include "symbols.h"

/* FUN_003034b0 0x3034B0, 336 bytes */
void FUN_003034b0(float *a, float *b, float *c)
{
    *a = 7.93951 + g_9e9790;
    *b = 139.915 + g_9e9794;
    *c = 1.0 + 0.15 * (float)(1653.922 + g_9e9798) / 182.0;
}
