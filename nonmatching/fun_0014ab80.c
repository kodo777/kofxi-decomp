/* NON-MATCHING best attempt: best 93.9%: FOLD SOLVED by '#pragma push / opt_propagation off / opt_common_subs off / pop' around the function with float locals mx=999.0f, d=255.0f, k=mx/d (runtime div.s, same 188 B length); table term must be a separate statement 'f = k*(float)a; f = f - (float)g_35e0e0[*(unsigned char*)&g_9cb26b & 7];' (one expression hoisted the table load: 57.9%); g_9cb26b read as unsigned char (lbu). Left: lui/ori register order for the 999/255 constants (target lui v0;ori v1,v0;lui v0) and f lands in ft0 instead of fv1, target clamps with mov.s fv1,fv0 (try a 'float z = 0.0f' local for compare+assign, swap mx/d declaration order). Same recipe should apply to FUN_0014aaf0. */
#include "symbols.h"

/* FUN_0014ab80 0x14AB80, 192 bytes */
#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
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
