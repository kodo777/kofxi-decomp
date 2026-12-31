/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_1dc0370 g_1dc0370_shared_h
#define g_9be688 g_9be688_shared_h
#define g_700000c0 g_700000c0_shared_h
#define g_700000d0 g_700000d0_shared_h
#define g_9cb280 g_9cb280_shared_h
#define math_sinDeg math_sinDeg_shared_h
#define math_cosDeg math_cosDeg_shared_h
#define FUN_00102810 FUN_00102810_shared_h
#define FUN_0010cee0 FUN_0010cee0_shared_h
#include "symbols.h"
#include "divcheck.h"
#include "ee_hw.h"
#undef g_1dc0370
#undef g_9be688
#undef g_700000c0
#undef g_700000d0
#undef g_9cb280
#undef math_sinDeg
#undef math_cosDeg
#undef FUN_00102810
#undef FUN_0010cee0

#define s128_1A0F90 __int128
typedef struct {
    unsigned int col;
    float x;
    float y;
    float r;
    unsigned int n;
} P3145a0;
extern int *g_1dc0370;
extern int g_9be688;
extern int g_700000c0[];
extern int g_700000d0[];
extern volatile unsigned char g_9cb280;
float math_sinDeg(int);
float math_cosDeg(int);
void FUN_00102810(int, void *);
void FUN_0010cee0(int);
void gfx_drawCircleCallback(P3145a0 *);

/* gfx_drawCircleCallback 0x3145A0, 1296 bytes */
/* desc: Draw-queue callback that draws a filled circle as a fan of the entry's segment count around its centre. */
void gfx_drawCircleCallback(P3145a0 *p)
{
    unsigned int c;
    unsigned int i;
    int a;
    unsigned int r;
    unsigned int n;
    float cx;
    float cy;
    float rad;
    float sn;
    float cs;
    unsigned int ang;
    int q;
    float dx;
    float dy;
    c = p->col;
    cx = p->x;
    cy = p->y;
    rad = p->r;
    n = p->n;
    a = (int)(((c & 0xFF000000) >> 24) + 1) / 2;
    g_1dc0370 = g_700000d0;
    ((unsigned long *)g_1dc0370)[0] = (unsigned long)(n + 2) | ((unsigned long)0x8000 | (unsigned long)0x2026C000 << 32);
    ((unsigned long *)g_1dc0370)[1] = 0x51;
    g_1dc0370 += 4;
    g_1dc0370[0] = (int)(c & 0xFF0000) >> 16;
    g_1dc0370[1] = (int)(c & 0xFF00) >> 8;
    g_1dc0370[2] = c & 0xFF;
    g_1dc0370[3] = a;
    g_1dc0370 += 4;
    g_1dc0370[0] = (int)cx * 16 + 0x6C00;
    g_1dc0370[1] =
        g_9cb280 ? ((int)((unsigned int)((int)cy * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000 : (int)cy * 16 + 0x7100;
    g_1dc0370[2] = -0x57CD;
    g_1dc0370[3] = 0;
    g_1dc0370 += 4;
    for (i = 0; i < n; i++) {
        ang = i * 360 / n;
        sn = math_sinDeg(ang);
        cs = math_cosDeg(ang);
        dx = rad * sn;
        dy = rad * cs;
        dx += cx;
        dy += cy;
        g_1dc0370[0] = (int)(c & 0xFF0000) >> 16;
        g_1dc0370[1] = (int)(c & 0xFF00) >> 8;
        g_1dc0370[2] = c & 0xFF;
        g_1dc0370[3] = a;
        g_1dc0370 += 4;
        g_1dc0370[0] = (int)dx * 16 + 0x6C00;
        g_1dc0370[1] =
            g_9cb280 ? ((int)((unsigned int)((int)dy * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000 : (int)dy * 16 + 0x7100;
        g_1dc0370[2] = -0x57CD;
        g_1dc0370[3] = 0;
        g_1dc0370 += 4;
    }
    dx = 0.0f;
    dy = rad;
    dx += cx;
    dy += cy;
    g_1dc0370[0] = (int)(c & 0xFF0000) >> 16;
    g_1dc0370[1] = (int)(c & 0xFF00) >> 8;
    g_1dc0370[2] = c & 0xFF;
    g_1dc0370[3] = a;
    g_1dc0370 += 4;
    g_1dc0370[0] = (int)dx * 16 + 0x6C00;
    g_1dc0370[1] =
        g_9cb280 ? ((int)((unsigned int)((int)dy * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000 : (int)dy * 16 + 0x7100;
    g_1dc0370[2] = -0x57CD;
    g_1dc0370[3] = 0;
    g_1dc0370 += 4;
    q = (n + 2) * 2 + 1;
    *(s128_1A0F90 *)g_700000c0 = 0;
    g_700000c0[0] = q + 0x10000000;
    *(s128_1A0F90 *)&g_700000d0[q * 4] = 0;
    g_700000d0[q * 4] = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, g_700000c0);
    while (EE_HW_R32(D2_CHCR) & 0x100)
        ;
}
