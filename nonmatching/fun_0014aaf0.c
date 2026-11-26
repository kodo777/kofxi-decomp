/* NON-MATCHING best attempt: best 72.4% (140 B, size matches): float m=999.0f, d=255.0f locals under #pragma push/opt_propagation off/opt_common_subs off/pop keep div.s at run time; return f - 999.0f rematerialises. opt_foldconstants off alone still folds (59.8%); opt_propagation off alone 60.7% (999 CSE'd into ft1). Left: register/schedule diffs (ours mtc1 v0,fv1/v1,fv0 swapped, 250.0f loaded earlier, f=0.0f re-mtc1 zero instead of mov.s from the compare 0). Untried: opt_common_subs off only, 250.0f as a local, mul written 250.0f*(m/d), other pragma combos (optsweep). */
#include "symbols.h"

#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off

/* FUN_0014aaf0 0x14AAF0, 144 bytes */
int FUN_0014aaf0(void)
{
    float m = 999.0f;
    float d = 255.0f;
    float f = m / d * 250.0f - g_35e0e0[*(unsigned char *)&g_9cb26b & 7];
    if (f < 0.0f) {
        f = 0.0f;
    }
    return f - 999.0f;
}

#pragma pop
