/* NON-MATCHING best attempt: best 94.3%: adding '#pragma opt_arithtransformation off' to the propagation/common_subs push fixes the f register (ft0->fv1 now right); left: lui/ori order of 999/255 consts (target lui v0;ori v1,v0;lui v0, ours lui v1;lui v0;ori v1,v1) and clamp emits 'mtc1 zero,fv1' where target 'mov.s fv1,fv0' (reuses the compare zero). Tried a 'float z=0.0f' local (assigned after the sub, or block-scoped): gets mov.s but reshuffles all FP regs, 92.4%, 184 B. Next: z declared before f/mx, or 'f = (f < 0.0f) ? 0.0f : f' style, or permuter on the 94.3% version */
#include "symbols.h"

/* FUN_0014ab80 0x14AB80, 192 bytes */
#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
#pragma opt_arithtransformation off
int FUN_0014ab80(unsigned int a)
{
    float mx = 999.0f;
    float d = 255.0f;
    float k = mx / d;
    float f = k * (float)a;
    f = f - (float)g_35e0e0[*(unsigned char *)&g_9cb26b & 7];
    if (f < 0.0f) {
        f = 0.0f;
    }
    return (int)(f - 999.0f);
}
#pragma pop
