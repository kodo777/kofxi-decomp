/* NON-MATCHING best attempt: best 86.9% (was 86.1%): declare float q; at function top and set q=112.0f; t=s/q, hoisted constant earlier (still 552 target vs 560 ours). Reorder x1 before s worse 78.5; both 82.2. Remaining prologue reg/constant schedule and f-reg swaps. */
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
    float q;

    p = i * 0x248;
    o = i * 0x38;
    x0 = FLD(float, g_bc11_0);
    s = *(short *)((char *)&g_sides[0].member[0].stunGauge + p
                   + *((unsigned char *)&g_sides[0].b28 + p) * 0x20);
    x1 = FLD(float, g_bc11_6);
    v[0][1] = FLD(float, g_bc11_1);
    y1 = FLD(float, g_bc11_4);
    q = 112.0f;
    t = s / q;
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
