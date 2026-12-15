/* NON-MATCHING best attempt: best 98.7%: drop common_subs/arith pragmas, keep only opt_propagation off: CSE then shares the compare zero (mov.s fv1,fv0 right) and the 999/255 lui order is right. Only diff left: final 999.0f. 'f - 999.0f' gets CSE-merged with mx (mx kept live in f3, 43 words); saved version uses 'f + -999.0f' (not merged, layout identical, but lui 0xc479+add.s vs target lui 0x4479+sub.s). Tried without success for an unmerged +999: int 999, mx reassigned before return, mx in inner block, k=999;k/=d, static const, inline helper (folds), 999.0/-(-999) (fold or libcall), opt_loop_invariants/treetransformation off, optimization_level 1-3, foldconstants off. Next: permuter on this version (score 3 words), or a form that kills CSE availability of 999 between start and return */
#include "symbols.h"

/* FUN_0014ab80 0x14AB80, 192 bytes
 * best 98.7%: opt_propagation off only (common_subs ON shares the compare
 * zero -> mov.s and fixes the 999/255 lui order). Only diff: the final
 * constant. 'f - 999.0f' is CSE-merged with mx (kept live in f3), so
 * 'f + -999.0f' is used here (lui 0xc479 + add.s where the target has
 * lui 0x4479 + sub.s). Need a spelling of the final 999.0f the CSE does not
 * merge with the first one.
 */
#pragma push
#pragma opt_propagation off
int FUN_0014ab80(unsigned int a)
{
    float mx = 999.0f;
    float d = 255.0f;
    float k = mx / d;
    float f = k * (float)a;
    f = f - (float)g_35e0e0[*(unsigned char *)&g_9cb26b & 7];
    if (f < 0.0f) {
        f = 0.0f;
    }
    return (int)(f + -999.0f);
}
#pragma pop
