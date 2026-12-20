/* NON-MATCHING best attempt: no gain: ternary condition/order variants keep 99.4% or lower (cond_eq0 97.9, not 93.5); comma-expression mask changes nothing. */
/* NON-MATCHING best attempt: no new gain beyond previous: raw local v plus opt_dead_assignments/propagation combos and casts still 99.4% with the lo/hi swap. */
/* NON-MATCHING best attempt: best 99.4%: lo/hi register swap only (target lo=v1 hi=a0). colorsolve: zext n51 (hi) must be created before andi n47 (lo); no single cost change does it. Tried 2026-12-15: hi assigned before lo (86.0, ori/andi order follows source), hi inline in ternary (82.5, not hoisted), load into a ushort v then lo/hi from v (99.4, no change), if/else into v then *p=v (99.4, no change), opt_propagation off (76.8), opt_common_subs off (86.2). lo/hi are not user-var nodes (copy-propagated into codegen temps), so declaration order cannot reach them */
#include "symbols.h"

extern int g_411d18;
extern unsigned short g_411d20[];
extern unsigned short g_35c258[];

#pragma push
#pragma opt_strength_reduction off
#pragma no_branch_likely on
#pragma opt_rebuildconditionals off
/* FUN_0012e930 0x12E930, 144 bytes */
int FUN_0012e930(void)
{
    unsigned int i;
    int j;
    unsigned short *s;
    int k;
    unsigned short *p;
    unsigned short lo, hi;
    g_411d18 = 0;
    for (i = 0, s = g_35c258, k = 0; i < 6; i++) {
        p = &g_411d20[k];
        j = 0;
        lo = *s & 0x7fff;
        hi = *s | 0x8000;
        do {
            *p = j ? hi : lo;
            j++;
            p++;
        } while (j < 16);
        s++;
        k += 16;
    }
    return 1;
}
#pragma pop
