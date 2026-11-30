/* NON-MATCHING best attempt: best 63.8%: scheduling-only (target: lui/addiu of 3rd base g_9be8dc after addiu a0; ours hoists lui v1 before it). Parked phase 2 tried: #pragma opt_propagation off (identical 63.8%), int off + pointer locals p1..p3 then stores (identical 63.8%), opt_common_subs off (worse, a2/a0 regs swap). Earlier: store permutations, unsigned/int off, struct-array form (worse), inline a*0xA0, halfword index, volatile casts. Sibling pad_startVibration (int off) matched; struct E9be8c0[2][4] (0x28) in fun_001a2e80.c. Likely needs permuter or a different original shape (inline helper?). */
/* NON-MATCHING best attempt: 63.8% best: only instruction scheduling of the 3rd lui/addiu/addu differs (target interleaves lui v1 later). Tried store permutations, unsigned off, struct-array form (worse), inline a*0xA0 per store, halfword-array index (&g)[a*0x50], volatile casts on stores 2-3 (all identical 63.8%). */
#include "symbols.h"

/* FUN_001a3130 0x1A3130, 80 bytes */
#pragma push
#pragma opt_common_subs off
void FUN_001a3130(unsigned char a)
{
    int off = a * 0xA0;
    *(unsigned short *)((char *)&g_9be8d2 + off) = 0;
    *(unsigned short *)((char *)&g_9be8e4 + off) = 0;
    *(unsigned short *)((char *)&g_9be8dc + off) = 0;
}
#pragma pop
