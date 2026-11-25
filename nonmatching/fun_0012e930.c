/* NON-MATCHING best attempt: best 96.2%: pragma push/opt_strength_reduction off/no_branch_likely on/pop + for(i=0,s=g_35c258,k=0;...) with p=&g_411d20[k], j=0 before lo/hi, *p = j ? hi : lo, decl order s before k (94.7->96.2). Left: g_411d20 base in v1 and lo in a1 (target base a1, lo v1), and target has an extra nop after else-arm move v0,v1 before the join (ours 1 word short). Untried: if(j)*p=hi;else *p=lo; (separate stores), lo/hi decl order, opt_repositioncode for the nop */
#include "symbols.h"

extern int g_411d18;
extern unsigned short g_411d20[];
extern unsigned short g_35c258[];

#pragma push
#pragma opt_strength_reduction off
#pragma no_branch_likely on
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
