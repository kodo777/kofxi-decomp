/* NON-MATCHING best attempt: best 98.7%: fixed y store order (y[0]=y[2]=y, y[1]=y[3]=y+h), q computed+stored BEFORE ox/oy (90->98.7), q->x[i]/q->y[i] indexing, 2nd expr a*s+b*c (fixes mtc1 order). Remaining: reg allocation only - ox/oy/strength-reduced ptr s4/s3/s5 vs target s5/s4/s3, sin/cos results fs0/fs1 swapped. Untried: float decl order with this layout, ox/oy decl/placement inside loop scope, explicit ptr with new layout */
#include "symbols.h"

extern float FUN_00312900(int a);

typedef struct Quad {
    int x[4];
    int y[4];
    int w, h, p5, p6, p7, p8, p2;
    unsigned char b3c, b3d, b3e;
    int p10;
} Quad;

extern Quad g_1cb0d00[];
extern int g_1cb0c68;

/* FUN_00302f50 0x302F50, 544 bytes */
void FUN_00302f50(int x, int y, int p2, unsigned w, unsigned h, int p5, int p6, int p7,
                  int p8, unsigned char p9, int p10, unsigned char p11, int ang)
{
    Quad *q;
    int i;
    int ox, oy;
    float c, s;

    q = &g_1cb0d00[g_1cb0c68];
    q->x[0] = q->x[1] = x;
    q->x[2] = q->x[3] = x + w;
    q->y[0] = q->y[2] = y;
    q->y[1] = q->y[3] = y + h;
    ox = x + (w >> 1);
    oy = y + (h >> 1);
    s = FUN_003128d0(ang);
    c = FUN_00312900(ang);
    for (i = 0; i < 4; i++) {
        int a, b;
        q->x[i] -= ox;
        b = q->y[i] - oy;
        q->y[i] = b;
        a = q->x[i];
        q->x[i] = (unsigned)(a * c - b * s + 0.5);
        q->y[i] = (unsigned)(a * s + b * c + 0.5);
        q->x[i] += ox;
        q->y[i] += oy;
    }
    q->w = w;
    q->h = h;
    q->p5 = p5;
    q->p6 = p6;
    q->p7 = p7;
    q->p8 = p8;
    g_1cb0c68++;
    q->p2 = p2;
    q->b3d = p11;
    q->b3c = p11;
    q->p10 = p10;
    q->b3e = p9;
}
