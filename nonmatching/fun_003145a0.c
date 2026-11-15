/* NON-MATCHING best attempt: best 57.7%: GS circle packet builder; frame 0xb0 vs 0xa0 (extra s8, float regs x/y/r shifted one up vs target f22/f21/f20+f23 cs), header dli const order differs; tried implicit float->int, ang CSE, r*sin fused, decl order, a360 accumulator */
#include "symbols.h"
#include "divcheck.h"

extern float FUN_00312900(int a);

typedef struct {
    unsigned int col;
    float x, y, r;
    unsigned int n;
} Circ3145a0;

#define YADJ(v) (g_9cb280 ? ((((v) - 0x8000) * 0x1c0) / 480) + 0x8000 : (v))

/* FUN_003145a0 0x3145A0, 1296 bytes */
void FUN_003145a0(Circ3145a0 *c)
{
    float cs, sn;
    unsigned int col = c->col;
    float x = c->x;
    unsigned int n = c->n;
    float y = c->y;
    float r = c->r;
    int a = ((col & 0xff000000) >> 24) + 1;
    int ha = a / 2;
    int cr, cg, cb;
    unsigned int i;
    int yy, xx;
    unsigned int ang, a360;
    long *hd = (long *)g_700000d0;

    g_1dc0370 = (int *)g_700000d0;
    hd[0] = (long)(n + 2) | 0x2026c0008000L << 32;
    hd[1] = 0x51;
    cb = col & 0xff;
    cr = (col & 0xff0000) >> 16;
    cg = (col & 0xff00) >> 8;
    g_1dc0370 += 4;
    g_1dc0370[0] = cr;
    g_1dc0370[1] = cg;
    g_1dc0370[2] = cb;
    g_1dc0370[3] = ha;
    g_1dc0370 += 4;
    xx = x;
    g_1dc0370[0] = xx * 16 + 0x6c00;
    yy = y;
    yy = yy * 16 + 0x7100;
    g_1dc0370[1] = YADJ(yy);
    g_1dc0370[2] = -0x57cd;
    g_1dc0370[3] = 0;
    g_1dc0370 += 4;
    for (i = 0, a360 = 0; i < n; i++, a360 += 360) {
        ang = a360 / n;
        cs = FUN_003128d0(ang);
        sn = r * FUN_00312900(ang);
        g_1dc0370[0] = cr;
        g_1dc0370[1] = cg;
        g_1dc0370[2] = cb;
        g_1dc0370[3] = ha;
        g_1dc0370 += 4;
        xx = r * cs + x;
        g_1dc0370[0] = xx * 16 + 0x6c00;
        yy = sn + y;
        yy = yy * 16 + 0x7100;
        g_1dc0370[1] = YADJ(yy);
        g_1dc0370[2] = -0x57cd;
        g_1dc0370[3] = 0;
        g_1dc0370 += 4;
    }
    g_1dc0370[0] = cr;
    g_1dc0370[1] = cg;
    g_1dc0370[2] = cb;
    g_1dc0370[3] = ha;
    g_1dc0370 += 4;
    xx = 0.0f + x;
    g_1dc0370[0] = xx * 16 + 0x6c00;
    yy = r + y;
    yy = yy * 16 + 0x7100;
    g_1dc0370[1] = YADJ(yy);
    g_1dc0370[2] = -0x57cd;
    g_1dc0370[3] = 0;
    g_700000c0 = 0;
    *(int *)&g_700000c0 = (n + 2) * 2 + 1 + 0x100000c0;
    ((__int128 *)g_700000d0)[(n + 2) * 2 + 1] = 0;
    *(int *)&((__int128 *)g_700000d0)[(n + 2) * 2 + 1] = 0x70000000;
    g_1dc0370 += 4;
    FUN_0010cee0(0, g_1dc0370, g_1dc0370);
    FUN_00102810(g_9be688, &g_700000c0);
    while (g_1000a000 & 0x100)
        ;
}
