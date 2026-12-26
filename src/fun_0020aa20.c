/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_1c0a460 g_1c0a460_shared_h
#define g_1c0a470 g_1c0a470_shared_h
#define g_1c0a070 g_1c0a070_shared_h
#define g_1c0a078 g_1c0a078_shared_h
#define g_9cb280 g_9cb280_shared_h
#define math_sinDeg math_sinDeg_shared_h
#define math_cosDeg math_cosDeg_shared_h
#define FUN_0020a680 FUN_0020a680_shared_h
#include "symbols.h"
#undef g_1c0a460
#undef g_1c0a470
#undef g_1c0a070
#undef g_1c0a078
#undef g_9cb280
#undef math_sinDeg
#undef math_cosDeg
#undef FUN_0020a680

#define s128_1A0F90 __int128
typedef union {
    s128_1A0F90 q;
    int w[4];
    unsigned long d[2];
    long s[2];
} Qw207f10;
extern Qw207f10 *g_1c0a460;
extern Qw207f10 *g_1c0a470;
extern int g_39a850[];
extern int g_39a860[];
extern int g_1c0a070;
extern int g_1c0a078;
extern volatile unsigned char g_9cb280;
float math_sinDeg(int);
float math_cosDeg(int);
unsigned int FUN_0020a680(unsigned char);
void FUN_0020aa20(int, int, unsigned int, unsigned int, int, unsigned int, int, int, int, int, int, int);

#ifdef __MWERKS__
/* dead-stripped stand-in: the original file compiled double code before this function, which changes its register allocation;
 * the linker dropped it as unreferenced (scripts/dstrip.py, docs/TOOLS.md "Dead-stripped functions") */
static int dstrip_isNegative(double x)
{
    return x < 0;
}
#endif

/* FUN_0020aa20 0x20AA20, 1536 bytes */
void FUN_0020aa20(int x, int y, unsigned int w, unsigned int h, int a, unsigned int k, int u, int v, int uw, int vh, int lay, int ang)
{
    int xs[4];
    int ys[4];
    int i;
    float si;
    float co;
    unsigned int n;
    Qw207f10 *P;
    int p;
    int q;
    unsigned long f;
    n = FUN_0020a680(k);
    P = (lay == 0) ? (g_1c0a470) : (g_1c0a460);
    si = math_sinDeg(ang);
    co = math_cosDeg(ang);
    xs[0] = (xs[1] = x);
    xs[2] = (xs[3] = x + w);
    ys[0] = (ys[2] = y);
    ys[1] = (ys[3] = y + h);
    for (i = 0; i < 4; i++) {
        xs[i] -= x + (w / 2);
        ys[i] -= y + (h / 2);
        p = xs[i];
        q = ys[i];
        xs[i] = (unsigned int)(0.5 + ((p * co) - (q * si)));
        ys[i] = (unsigned int)(0.5 + ((p * si) + (q * co)));
        xs[i] += x + (w / 2);
        ys[i] += y + (h / 2);
    }
    P[0].d[0] = (((unsigned long)0x10000000) << 32) | 4;
    P[0].d[1] = 0xE;
    P[1].d[0] = 0;
    P[1].d[1] = 0x3F;
    P[2].d[0] =
        ((g_39a850[n] | ((((unsigned long)6) << 32) | 0x61310000)) | (((unsigned long)g_39a860[n]) << 37)) | (((unsigned long)0x20000000) << 32);
    P[2].d[1] = 6;
    f = (g_9cb280) ? (1) : (0);
    P[3].d[0] = (f << 5) | (f << 6);
    P[3].d[1] = 0x14;
    P[4].d[0] = 5;
    P[4].d[1] = 8;
    P[5].d[0] = (((unsigned long)0xC0AA4000) << 32) | 0x8001;
    P[5].d[1] = (((unsigned long)0x04134134) << 32) | 0x13413413;
    P[6].w[0] = (u * 16) + 8;
    P[6].w[1] = (v * 16) + 8;
    P[6].w[2] = 0;
    P[6].w[3] = 0;
    P[7].w[0] = 0x80;
    P[7].w[1] = 0x80;
    P[7].w[2] = 0x80;
    P[7].w[3] = a;
    P[8].w[0] = (xs[0] * 16) + 0x6C00;
    P[8].w[1] = (g_9cb280) ? ((~0xF) & ((((((int)((ys[0] * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000))
                             : ((ys[0] * 16) + 0x7100);
    P[8].w[2] = 0xFFFFA833;
    P[8].w[3] = 0;
    P[9].w[0] = u * 16;
    P[9].w[1] = (v + vh) * 16;
    P[9].w[2] = 0;
    P[9].w[3] = 0;
    P[10].w[0] = 0x80;
    P[10].w[1] = 0x80;
    P[10].w[2] = 0x80;
    P[10].w[3] = a;
    P[11].w[0] = (xs[1] * 16) + 0x6C00;
    P[11].w[1] = (g_9cb280) ? (((((((int)((ys[1] * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                              : ((ys[1] * 16) + 0x7100);
    P[11].w[2] = 0xFFFFA833;
    P[11].w[3] = 0;
    P[12].w[0] = (u + uw) * 16;
    P[12].w[1] = v * 16;
    P[12].w[2] = 0;
    P[12].w[3] = 0;
    P[13].w[0] = 0x80;
    P[13].w[1] = 0x80;
    P[13].w[2] = 0x80;
    P[13].w[3] = a;
    P[14].w[0] = (xs[2] * 16) + 0x6C00;
    P[14].w[1] = (g_9cb280) ? (((((((int)((ys[2] * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                              : ((ys[2] * 16) + 0x7100);
    P[14].w[2] = 0xFFFFA833;
    P[14].w[3] = 0;
    P[15].w[0] = (u + uw) * 16;
    P[15].w[1] = (v + vh) * 16;
    P[15].w[2] = 0;
    P[15].w[3] = 0;
    P[16].w[0] = 0x80;
    P[16].w[1] = 0x80;
    P[16].w[2] = 0x80;
    P[16].w[3] = a;
    P[17].w[0] = (xs[3] * 16) + 0x6C00;
    P[17].w[1] = (g_9cb280) ? (((((((int)((ys[3] * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                              : ((ys[3] * 16) + 0x7100);
    P[17].w[2] = 0xFFFFA833;
    P[17].w[3] = 0;
    if (lay == 0) {
        g_1c0a070++;
        g_1c0a470 = P + 18;
    } else {
        g_1c0a078++;
        g_1c0a460 = P + 18;
    }
}
