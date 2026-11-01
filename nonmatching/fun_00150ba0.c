/* NON-MATCHING best attempt: best ~70%: struct stride 0x18 {float v[2]; volatile u8 n[2]}; 0.01f*(float)n+v gives adda/madd but CW hoists const lui/ori/mtc1 before lbu in target and shares different address calc; tried single/two symbols (0x92f13c vals, 0x92f144 counts), local k, volatile ptr */
#include "symbols.h"

/* FUN_00150ba0 0x150BA0, 288 bytes */
float FUN_00150ba0(unsigned char idx, int sel)
{
    float r;
    if (sel) {
        r = 0.01f * (float)g_92f144[idx].n[1] + g_92f13c[idx].v[1];
        g_92f144[idx].n[1]++;
        return r;
    }
    r = 0.01f * (float)g_92f144[idx].n[0] + g_92f13c[idx].v[0];
    g_92f144[idx].n[0]++;
    return r;
}
