/* NON-MATCHING best attempt: best 99.4%: group-D rule is fully satisfied (no_branch_likely gives the target's beqz+nop / b with moved slot move v0,a0 / nop after the join; branch layout and size identical), so the remaining difference breaks no part of the delay-slot rule: it is register allocation only (target lo=v1, hi=a0; ours lo=a0, hi=v1). Tried 2026-12-11: *p = !j ? lo : hi (93.5, adds sltu/xori), lo int + hi ushort (99.1: hi=a0 right, but lo takes a1 and the g_411d20 base takes v1; target base=a1, lo=v1), decl order hi/lo with lo int (no change), lo ushort + hi int with (unsigned short) cast (98.8), both int + cast on hi (99.1, same as lo int). Untried: base pointer as a local (unsigned short *b = g_411d20 hoisted), permuter on the lo-int form (lo/base swap) */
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
