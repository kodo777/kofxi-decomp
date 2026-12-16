/* NON-MATCHING best attempt: best 81.7% (136 B vs 140): C89 statements under push/opt_propagation off/opt_common_subs off/pop: m=999; d=255; f=m/d; p=&g_35e0e0[(u8)g_9cb26b&7]; s=250; f=f*s-*p; z=0; if(f<z)f=z; return f-999.0f. Assigning s=250 after the pointer moves the mtc1 250 + mul.s after the address calc like the target (81.2->81.7), but its lui sinks there too (target luis 999,250,255 all at the top, mtc1 250 late with a nop) and the target's 2nd nop (after mtc1 zero) is missing; registers differ (target div into f1, mul into f2). Tried: f=m/d then f=f*s-tbl as two statements with the old decl-init locals 81.2% (no change); s=250 assigned at the top with the pointer form 80.7%. Untried: s as an int-bit-pattern / volatile local to keep lui early, z assigned before the load, int t=*p temp, optsweep on this form. */
#include "symbols.h"

#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off

/* FUN_0014aaf0 0x14AAF0, 144 bytes */
int FUN_0014aaf0(void)
{
    float m;
    float s;
    float d;
    float z;
    float f;
    int *p;
    m = 999.0f;
    d = 255.0f;
    f = m / d;
    p = &g_35e0e0[*(unsigned char *)&g_9cb26b & 7];
    s = 250.0f;
    f = f * s - *p;
    z = 0.0f;
    if (f < z) {
        f = z;
    }
    return f - 999.0f;
}

#pragma pop
