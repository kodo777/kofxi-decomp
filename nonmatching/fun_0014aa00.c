/* NON-MATCHING best attempt: best 99.1%: fold solved via 0x14AB80 recipe (pragma push/opt_propagation off/opt_common_subs off/pop, float locals mx=999,d=255,k=mx/d, table sub as separate statement, *(unsigned char*)&g_9cb26b) 93.2%; unsigned short v (daddiu, branch shape) 98.7%; float z=0.0f local for compare+assign (mov.s clamp) 99.1%. Left: FP regalloc only (target f in fv1, zero in fv0; ours f in ft0, table/zero fv0/fv1 swapped). Try f -= table RMW, a new local for the sub result, z declaration order. */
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
    f = f - (float)g_35e0e0[*(unsigned char *)&g_9cb26b & 7];
    z = 0.0f;
    if (f < z) {
        f = z;
    }
    return (int)(f - 999.0f);
}
#pragma pop
