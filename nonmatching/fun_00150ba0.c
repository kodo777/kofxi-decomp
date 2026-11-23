/* NON-MATCHING best attempt: best 71.0%: output identical across (int idx + u8 local i), (unsigned int) cast of count, v+0.01f*n vs n*0.01f+v, float local for converted count; target still materialises 0.01f (lui/ori/mtc1 f3) before the lbu and keeps idx in a1, 280 vs 272 bytes (target has extra mtc1/nop pairs). Untried: inlined static helper taking the 0.01f scale as a float arg / pointer args (count ptr, val ptr), 2D n[2] indexed by sel, double-typed constant */
/* NON-MATCHING best attempt: best ~70%: struct stride 0x18 {float v[2]; volatile u8 n[2]}; 0.01f*(float)n+v gives adda/madd but CW hoists const lui/ori/mtc1 before lbu in target and shares different address calc; tried single/two symbols (0x92f13c vals, 0x92f144 counts), local k, volatile ptr */
#include "symbols.h"

/* FUN_00150ba0 0x150BA0, 288 bytes */
float FUN_00150ba0(int idx, int sel)
{
    float r;
    float f;
    unsigned char i;
    if (sel) {
        i = idx;
        f = (unsigned int)g_92f144[i].n[1];
        r = f * 0.01f + g_92f13c[i].v[1];
        g_92f144[i].n[1]++;
        return r;
    }
    i = idx;
    f = (unsigned int)g_92f144[i].n[0];
    r = f * 0.01f + g_92f13c[i].v[0];
    g_92f144[i].n[0]++;
    return r;
}
