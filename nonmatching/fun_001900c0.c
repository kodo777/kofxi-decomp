/* NON-MATCHING best attempt: best 69.8%: use separate per-field syms g_bc11_0/1/2/4/6 + g_9bc912/914 at char-offset i*0x38 (target re-lui's each field, no struct base); colour is 0xffff0000 (not ...0001) for b34==0 and bit4 set, -1 else; if (b34 != 0) {if (++h912 & 4)...} else ... order gave +5%. Moving s load before x0 = worse (60%), chained v[5..7][3]=0 untested alone. Left: start i*0x248 vs i*0x38 regalloc, fp reg choice, v[5..7][3] zeros via move v0,zero vs v[4][3] via zero reg, tail sw dup */
#include "symbols.h"

extern float g_bc11_0, g_bc11_1, g_bc11_2, g_bc11_4, g_bc11_6;
extern short g_9bc912;
extern unsigned char g_9bc914;
extern void FUN_00304b30(float *a, int b, int c);

#define FLD(T, sym) (*(T *)((char *)&sym + o))

/* FUN_001900c0 0x1900C0, 560 bytes */
void FUN_001900c0(int i)
{
    float v[8][4];
    float x0, x1, y1, t;
    short s;
    int o;
    int c;

    o = i * 0x38;
    x0 = FLD(float, g_bc11_0);
    s = *(short *)((char *)&g_sides[0].member[0].s0c + i * 0x248
                   + *((unsigned char *)&g_sides[0].b28 + i * 0x248) * 0x20);
    v[0][1] = FLD(float, g_bc11_1);
    x1 = FLD(float, g_bc11_6);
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
    *(int *)&v[5][3] = 0;
    *(int *)&v[6][3] = 0;
    *(int *)&v[7][3] = 0;
    *(int *)&v[1][3] = *(int *)&v[0][3];
    *(int *)&v[4][3] = 0;
    *(int *)&v[2][3] = *(int *)&v[0][3];
    *(int *)&v[3][3] = *(int *)&v[0][3];
    FUN_00304b30(&v[0][0], 8, 1);
}
