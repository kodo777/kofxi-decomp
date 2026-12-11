/* NON-MATCHING best attempt: best 99.0%: parked phase 2026-12-12: float decl 'float s, c;' fixed sin/cos fs1/fs0 (98.7->99.0); explicit 'int *p' loop (p[0]/p[4], for(i=0,p=q->x;..;i++,p++)) same 99.0. Remaining: register colouring only, not the scheduler (rule E does not apply: instruction order is identical) - loop ptr s5 vs target s3, ox/oy s4/s3 vs s5/s4, tail temp a0 vs a2. Tried decl orders of p (before i: ox/oy right but q/p swap s0/s1, 98.0/98.8; after i or after ox/oy: 99.0). Untried: tail temp a2 hint (some value live/reused), ptr to y half (p=q->y, p[-4]), do-while, pragma optsweep settings */
#include "symbols.h"

extern float math_cosDeg(int a);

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
    int *p;
    int ox, oy;
    float s, c;

    q = &g_1cb0d00[g_1cb0c68];
    q->x[0] = q->x[1] = x;
    q->x[2] = q->x[3] = x + w;
    q->y[0] = q->y[2] = y;
    q->y[1] = q->y[3] = y + h;
    ox = x + (w >> 1);
    oy = y + (h >> 1);
    s = math_sinDeg(ang);
    c = math_cosDeg(ang);
    for (i = 0, p = q->x; i < 4; i++, p++) {
        int a, b;
        p[0] -= ox;
        b = p[4] - oy;
        p[4] = b;
        a = p[0];
        p[0] = (unsigned)(a * c - b * s + 0.5);
        p[4] = (unsigned)(a * s + b * c + 0.5);
        p[0] += ox;
        p[4] += oy;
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
