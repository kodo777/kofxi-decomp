/* NON-MATCHING best attempt: best 64.6%: index/address setup order differs at start (target computes i*0x38 and i*0x248 separately, x0 load via v1 before b28 lbu); tried struct/short s/stride-cast for g_sides/colour stored in v[0][3] in branches; 0x9bc8e0 is a 0x38-stride struct (g_9bc8e0 added to calib) */
#include "symbols.h"

typedef struct G9bc8e0 {
    float f00, f04, f08, pad0c, f10, pad14, f18;
    unsigned char pad1c[0x32 - 0x1c];
    short h32;
    unsigned char b34;
    unsigned char pad35[3];
} G9bc8e0;
extern G9bc8e0 g_9bc8e0[];
extern void FUN_00304b30(float *a, int b, int c);

/* FUN_001900c0 0x1900C0, 560 bytes */
void FUN_001900c0(int i)
{
    float v[8][4];
    float x0, x1, y1, t;
    short s;

    x0 = g_9bc8e0[i].f00;
    s = *(short *)((char *)&g_sides[0].member[0].s0c + i * 0x248
                   + *((unsigned char *)&g_sides[0].b28 + i * 0x248) * 0x20);
    v[0][1] = g_9bc8e0[i].f04;
    x1 = g_9bc8e0[i].f18;
    y1 = g_9bc8e0[i].f10;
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
    v[0][2] = g_9bc8e0[i].f08;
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
        g_9bc8e0[i].b34 = 0;
    }
    if (s < 29) {
        g_9bc8e0[i].b34 = 1;
    }
    if (g_9bc8e0[i].b34 == 0) {
        *(int *)&v[0][3] = 0xffff0001;
    } else {
        g_9bc8e0[i].h32++;
        if (g_9bc8e0[i].h32 & 4) {
            *(int *)&v[0][3] = 0xffff0000;
        } else {
            *(int *)&v[0][3] = -1;
        }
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
