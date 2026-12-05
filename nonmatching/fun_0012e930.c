/* NON-MATCHING best attempt: best 99.4%: + #pragma opt_rebuildconditionals off (inside push/pop with opt_strength_reduction off, no_branch_likely on) fixes size and the nop (96.2->99.4). Left: only lo/hi register swap (target lo=v1, hi=a0; ours lo=a0, hi=v1); t0..t2 vs a4..a6 are the same regs. Tried without gain: lo/hi decl order (no change), if(j)*p=hi;else*p=lo (84.9), temp v=*s (no change), hi computed before lo (86.0: regs become right but lhu/andi schedule differs, with or without temp v). Untried: permuter (register-only), *p = !j ? lo : hi, lo/hi as int */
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
