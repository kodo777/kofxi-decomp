/* NON-MATCHING best attempt: no new gain: typed Q128_1da g_1da2ab0[] array forms (index/pointer add/cast, both operand orders) all produce identical 94.3% code; addiu a1 scheduling unchanged. */
/* NON-MATCHING best attempt: best 94.3%: unchanged, only diff is addiu a1,%lo(g_1da2ab0) right after sq (ours) vs after lui a3/lui v0 (target). Parked phase 2 tries: FUN_0010cee0(0) one-arg call (identical 94.3%, a1 still holds p, so a1 is not tied to an arg), shared n=i*3 with n*4/n*0x40 and constant-first operands (identical 94.3%), p computed before the g_1da2aa0 stores (worse, the stores get rescheduled). Scheduling of this addiu does not respond to expression shape; untried: typed extern Q128 g_1da2ab0[] in symbols.h, permuter */
#include "symbols.h"

/* FUN_0031ea90 0x31EA90, 160 bytes */
void FUN_0031ea90(void)
{
    Q128_1da *p;
    g_1da2aa0 = 0;
    *(unsigned int *)&g_1da2aa0 = g_1da2a90 * 0xC + 0x10000000;
    p = (Q128_1da *)(g_1da2a90 * 0xC0 + g_1da2ab0);
    *p = 0;
    *(unsigned int *)p = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1da2aa0);
    while (*(volatile unsigned int *)0x1000a000 & 0x100) ;
}
