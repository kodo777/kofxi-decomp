/* NON-MATCHING best attempt: no new gain: all pragma variants preserve 99.6% and statement reorder ABC only keeps it (other 5 permutations 19-96.8%). */
/* NON-MATCHING best attempt: best 99.6%: only the 3 prologue arg moves are ordered differently (target c,a,b; ours a,b,c). diag.log (fn.py explain --keep) shows the cause: the entry dmoves are in the IR in param order. After colouring each dmove waits for the sq of its s-reg, and the tie goes by IR order, so the target must have had c's dmove first in the IR, or a backend copy of c in block 0 that its move uncovers. 2026-12-15 failed: renamed params, register a,b, *a++/*b++, p=c copy (+opt_propagation/dead_assignments/common_subs off: worse), p=c;c=0, static inline set_c(c), dummy 4th param; the frontend removes every copy before the backend. Untried: ubprobe with a copy variant (backend CopyPropagation residue), float[3] view, struct pointers */
/* 2026-12-15 (diag.log of fn.py explain --keep): the order is the IR order of the entry dmoves (a,b,c from the param list); post-colour each dmove waits on its s-reg's sq, ties then go by IR order, so the target needs c's dmove first in the IR or a block-0 successor of c's move (a backend copy). Failed: renamed params, register a,b, *a++/*b++, copy p=c (+opt_propagation/dead_assignments/common_subs off: worse), p=c;c=0, static inline set_c(c), dummy 4th param. All copies are removed by the frontend before the backend. */
/* NON-MATCHING best attempt: best 99.6%: only the prologue arg-move order differs (target a2->s0, a0->s2, a1->s1; ours a0,a1,a2 = param order). Breaks the E-rule "tie keeps source order": the three moves are equal class and tie, and the target picks c first though c's chain (store *c last) has the LEAST height, so neither height nor uncovered-successors explains it; the order appears to be fixed before scheduling (#pragma scheduling off gives identical output). Failed 2026-11-26: opt_propagation off, void *c, register float *c, K&R with c first, two-store *c. Failed 2026-12-11 (all 99.6% unless noted): local copies pc,pa,pb (propagated away), static inline set3(c,a,b), opt_common_subs off (worse), scheduling off (identical), a,b as void * with casts, comma form *c = (*a=..., *b=..., expr). Untried: g_9e9790..98 as float[3] view, 4th dummy param, a,b,c as struct pointers, a caller-side inline origin. */
#include "symbols.h"

/* FUN_003034b0 0x3034B0, 336 bytes */
void FUN_003034b0(float *a, float *b, float *c)
{
    *a = 7.93951 + g_9e9790;
    *b = 139.915 + g_9e9794;
    *c = 1.0 + 0.15 * (float)(1653.922 + g_9e9798) / 182.0;
}
