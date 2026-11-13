/* NON-MATCHING best attempt: best 90.0%: unsigned w/h, chained stores, (unsigned) cast on float->int, struct Quad fit; remaining diff is prologue register assignment (ox/oy/ptr in s5/s4/s3 vs ours s4/s3/s5, fs0/fs1 swapped for sin/cos, base lui placed early in target) not solved by local decl order or explicit pointer */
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
    int *px, *py;

    ox = x + (w >> 1);
    oy = y + (h >> 1);
    q = &g_1cb0d00[g_1cb0c68];
    q->x[0] = q->x[1] = x;
    q->x[2] = q->x[3] = x + w;
    q->y[0] = q->y[1] = y;
    q->y[2] = q->y[3] = y + h;
    s = FUN_003128d0(ang);
    c = FUN_00312900(ang);
    px = q->x;
    for (i = 0; i < 4; i++, px++) {
        int a, b;
        px[0] -= ox;
        b = px[4] - oy;
        px[4] = b;
        a = px[0];
        px[0] = (unsigned)(a * c - b * s + 0.5);
        px[4] = (unsigned)(b * c + a * s + 0.5);
        px[0] += ox;
        px[4] += oy;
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
