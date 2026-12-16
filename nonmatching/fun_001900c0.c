/* NON-MATCHING best attempt: best 86.1%: (was 76.5) #pragma opt_propagation off around the function + 'c = 0; v[5..7][3] = c;' (v[4][3] = 0 literal) fixed the whole tail (move v0,zero / sw zero 0x5c); chained assignment or a plain local without the pragma was neutral (propagated to zero). Left: prologue only - lbu b28 index lands in a2 not a0, stunGauge base in a1 not a2, bc11_6 addr/load and lui 0x42e0 (112.0f) hoisted early in target, div.s operands swapped (s in f0, 112 in f2), 9cb280 lui later, f-reg swaps downstream. Next: try t = s / 112.0f with 112.0f in a float local, or reorder x1/s loads under the pragma (earlier order results were measured without it). */
#include "symbols.h"

extern float g_bc11_0, g_bc11_1, g_bc11_2, g_bc11_4, g_bc11_6;
extern short g_9bc912;
extern unsigned char g_9bc914;
extern void FUN_00304b30(float *a, int b, int c);

#define FLD(T, sym) (*(T *)((char *)&sym + o))

/* FUN_001900c0 0x1900C0, 560 bytes */
#pragma push
#pragma opt_propagation off
void FUN_001900c0(int i)
{
    float v[8][4];
    float x0, x1, y1, t;
    short s;
    int p;
    int o;
    int c;

    p = i * 0x248;
    o = i * 0x38;
    x0 = FLD(float, g_bc11_0);
    s = *(short *)((char *)&g_sides[0].member[0].stunGauge + p
                   + *((unsigned char *)&g_sides[0].b28 + p) * 0x20);
    x1 = FLD(float, g_bc11_6);
    v[0][1] = FLD(float, g_bc11_1);
    y1 = FLD(float, g_bc11_4);
    t = s / 112.0f;
    v[0][0] = x0;
    v[6][0] = x1;
    v[7][0] = x1;
    v[1][0] = x0;
    v[1][1] = y1;
    v[2][0] = x0 + (x1 - x0) * t;
    v[3][0] = v[2][0];
    v[4][0] = v[2][0];
    v[5][0] = v[2][0];
    if (g_9cb280 == 1) {
        v[1][1] = y1 + 1.0f;
    }
    v[0][2] = FLD(float, g_bc11_2);
    v[1][2] = v[0][2];
    v[2][1] = v[0][1];
    v[3][1] = v[1][1];
    v[4][1] = v[0][1];
    v[5][1] = v[1][1];
    v[6][1] = v[0][1];
    v[7][1] = v[1][1];
    v[2][2] = v[0][2];
    v[3][2] = v[0][2];
    v[4][2] = v[0][2];
    v[5][2] = v[0][2];
    v[6][2] = v[0][2];
    v[7][2] = v[0][2];
    if (s >= 37) {
        FLD(unsigned char, g_9bc914) = 0;
    }
    if (s < 29) {
        FLD(unsigned char, g_9bc914) = 1;
    }
    if (FLD(unsigned char, g_9bc914) != 0) {
        if (++FLD(short, g_9bc912) & 4) {
            *(int *)&v[0][3] = 0xffff0000;
        } else {
            *(int *)&v[0][3] = -1;
        }
    } else {
        *(int *)&v[0][3] = 0xffff0000;
    }
    c = 0;
    *(int *)&v[5][3] = c;
    *(int *)&v[6][3] = c;
    *(int *)&v[7][3] = c;
    *(int *)&v[1][3] = *(int *)&v[0][3];
    *(int *)&v[4][3] = 0;
    *(int *)&v[2][3] = *(int *)&v[0][3];
    *(int *)&v[3][3] = *(int *)&v[0][3];
    FUN_00304b30(&v[0][0], 8, 1);
}
#pragma pop
