/* NON-MATCHING best attempt: best 81.2% (132 B vs 140): locals m=999,s=250,d=255,z=0 (decl order m,s,d,z) under push/opt_propagation off/opt_common_subs off/pop; f=m/d*s - tbl; if (f<z) f=z; return f-999.0f. z local gives the target's mov.s from the compare zero (72.4->81.2). Left: target mtc1s 250 late (after the table address, then nop + mul.s right before lwc1), ours does mtc1+mul.s early, so 2 nops missing; lui order 999,250,255 in target vs ours 255,999,250. Tried: 250 literal with z local 74.1%; decl order s,m,d,z 75.2%. Untried: f computed in two statements (f=m/d; f=f*s-tbl), s used via a separate temp after the load, other pragma combos. */
#include "symbols.h"

#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off

/* FUN_0014aaf0 0x14AAF0, 144 bytes */
int FUN_0014aaf0(void)
{
    float m = 999.0f;
    float s = 250.0f;
    float d = 255.0f;
    float z = 0.0f;
    float f = m / d * s -g_35e0e0[*(unsigned char *)&g_9cb26b & 7];
    if (f < z) {
        f = z;
    }
    return f - 999.0f;
}

#pragma pop
