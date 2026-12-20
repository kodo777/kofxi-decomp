/* NON-MATCHING best attempt: best 91.4% (was 91.3%): use original D_0092F140 symbol for g_92f13c[0].v[1] (fixes reloc name); remaining: sb is scheduled into mtc1-zero->adda.s hazard nop (target keeps nop, adda.s, sb, b, madd.s); no_branch_likely/common_subs/propagation/strength/dead_assignments off and r=0/r+= alternatives do not help. */
/* NON-MATCHING best attempt: no new gain: reordered increment/r, assignment increment, r=0 then += forms, operand order, no_branch_likely/opt_common_subs/opt_propagation all stay 91.3% or worse; hazard nop before adda and sb placement unchanged. */
/* NON-MATCHING best attempt: best 91.3%: unchanged. Tried 2026-12-16: #pragma opt_propagation off (no change, 91.3%); r=0.01f*c; n++; return v+r (73.3%: no madd, add.s, regs shift); volatile float load of v (80.1%: lui/addu use v0, madd lost to delay-slot copy). Remaining: sb fills mtc1-zero->adda hazard slot in ours; target keeps nop, adda; sb; madd. Untried: no_branch_likely, opt_common_subs off, r=0 then r+=v, r+=0.01f*c, n++ via plain char* (non-volatile) with the reload forced by an intervening aliasing store */
#include "symbols.h"

extern char D_0092F140[];
/* FUN_00150ba0 0x150BA0, 288 bytes */
#pragma push
#pragma opt_addtogetherconstantpartsoftreeexpressions off
float FUN_00150ba0(unsigned char idx, int sel)
{
    unsigned int c;
    float r;
    if (sel) {
        c = *(volatile unsigned char *)((char *)&g_92f144[0].n[1] + idx * 0x18);
        r = *(float *)(D_0092F140 + idx * 0x18) + 0.01f * c;
        (*(volatile unsigned char *)((char *)&g_92f144[0].n[1] + idx * 0x18))++;
        return r;
    }
    c = g_92f144[idx].n[0];
    r = g_92f13c[idx].v[0] + 0.01f * c;
    g_92f144[idx].n[0]++;
    return r;
}
#pragma pop
