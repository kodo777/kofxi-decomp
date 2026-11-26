/* NON-MATCHING best attempt: best 77.5%: unsigned char idx PARAM + unsigned int count local c + return 0.01f*c+v + opt_addtogetherconstantpartsoftreeexpressions off pragma: length now matches (280) and 0.01f lui/ori/mtc1 f3 hoisted before lbu like target, idx in a1 (was 71.5% with pragma alone, 71% without; inline helper(float k, n*, v*) identical to 71%). Left: ours does c=n; n++ before the float math (second lbu+sb scheduled early), target increments after the madd inputs -> next try r=0.01f*c+v; n++; return r; with c from the same lbu; also target bases n via g_92f144+1 and v via 0x92f140 per-branch (ours folds +1/+4 into lbu/lwc1 offsets) - try &g_92f144[idx].n[1] pointer local / opt_propagation off */
/* NON-MATCHING best attempt: best ~71.5%: struct stride 0x18 {float v[2]; volatile u8 n[2]}; 0.01f*(float)n+v gives adda/madd but CW hoists const lui/ori/mtc1 before lbu in target and shares different address calc; tried single/two symbols (0x92f13c vals, 0x92f144 counts), local k, volatile ptr, inline helper(float k, n*, v*), opt_addtogetherconstantpartsoftreeexpressions off (71.5%), u8 param + unsigned int count local */
#include "symbols.h"

/* FUN_00150ba0 0x150BA0, 288 bytes */
#pragma push
#pragma opt_addtogetherconstantpartsoftreeexpressions off
float FUN_00150ba0(unsigned char idx, int sel)
{
    unsigned int c;
    if (sel) {
        c = g_92f144[idx].n[1];
        g_92f144[idx].n[1]++;
        return 0.01f * c + g_92f13c[idx].v[1];
    }
    c = g_92f144[idx].n[0];
    g_92f144[idx].n[0]++;
    return 0.01f * c + g_92f13c[idx].v[0];
}
#pragma pop
