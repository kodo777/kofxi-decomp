/* NON-MATCHING best attempt: best 99.1%: FP regalloc only (target: k*v product ft0, sub result fv1 = new value, zero fv0; ours result coalesced with f in ft0, table/zero fv0/fv1 swapped). Tried (parked tier 2026-12-15): f -= table RMW (99.1%, same diff); z declared before f (97.5%: product moves to fv1, zero to ft0, drops a nop); new local g for the sub result (97.5%, same as z-first); z = 0.0f assigned before the table sub (97.5%, no change; colorsolve wanted zero created before the table-address lui). Next: permuter, or zero as a literal 0.0f in compare+assign with g local, or int-index temp for the table. */
/* NON-MATCHING best attempt: best 99.1%: fold solved with the 0x14AB80 recipe (pragma opt_propagation/opt_common_subs off, float locals mx/d/k, table term as separate statement, lbu of g_9cb26b) -> 93.2%; unsigned short v gives daddiu + the id-compare branch shape -> 98.7%; float z = 0.0f for compare+assign gives mov.s clamp -> 99.1%. Left: FP regalloc only, ours f in ft0 and table/zero swapped fv0/fv1 (target f lands in fv1, zero in fv0). Next: f -= table as RMW, new local for the subtraction result, z declared before f / assigned earlier. */
#include "symbols.h"

/* FUN_0014aa00 0x14AA00, 240 bytes */
#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
int FUN_0014aa00(unsigned int arg0)
{
    unsigned int id = arg0 & 0xFFFF;
    unsigned short v;
    float mx;
    float d;
    float k;
    float f;
    float z;
    if (id == 0x10F || id == 0x110 || (id - 0x112) < 2) {
        v = 0xDC;
    } else {
        v = 0xE6;
    }
    mx = 999.0f;
    d = 255.0f;
    k = mx / d;
    f = k * (float)v;
    f -= (float)g_35e0e0[*(unsigned char *)&g_9cb26b & 7];
    z = 0.0f;
    if (f < z) {
        f = z;
    }
    return (int)(f - 999.0f);
}
#pragma pop
