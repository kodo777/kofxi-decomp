/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_9bd9c0 g_9bd9c0_shared_h
#define g_1dc0370 g_1dc0370_shared_h
#define g_9be688 g_9be688_shared_h
#define g_700000c0 g_700000c0_shared_h
#define g_700000d0 g_700000d0_shared_h
#define g_70000190 g_70000190_shared_h
#define g_1da4790 g_1da4790_shared_h
#define g_70000060 g_70000060_shared_h
#define g_9bd9c8 g_9bd9c8_shared_h
#define g_9cb280 g_9cb280_shared_h
#define gfx_texSizeLog2 gfx_texSizeLog2_shared_h
#define FUN_001014c8 FUN_001014c8_shared_h
#define FUN_00102810 FUN_00102810_shared_h
#define FUN_0010cee0 FUN_0010cee0_shared_h
#include "symbols.h"
#include "ee_hw.h"
#undef g_9bd9c0
#undef g_1dc0370
#undef g_9be688
#undef g_700000c0
#undef g_700000d0
#undef g_70000190
#undef g_1da4790
#undef g_70000060
#undef g_9bd9c8
#undef g_9cb280
#undef gfx_texSizeLog2
#undef FUN_001014c8
#undef FUN_00102810
#undef FUN_0010cee0

#define s128_1A0F90 __int128
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned int col;
    int k18;
} V31b310;
typedef struct {
    int pal;
    signed char *px;
    int n;
    int kC;
    V31b310 v[4];
} P31bda0;
extern float g_9bd9c0;
extern int *g_1dc0370;
extern int g_9be688;
extern int g_700000c0[];
extern int g_700000d0[];
extern int g_70000190[];
extern signed char *g_1da4790;
extern signed char g_70000060[];
extern unsigned char g_9bd9c8;
extern volatile unsigned char g_9cb280;
int gfx_texSizeLog2(int);
void FUN_00101150(int, int);
void FUN_001014c8(void *, short, int, int, int, int, short, short);
void FUN_001017f0(void *, void *);
void FUN_00102810(int, void *);
void FUN_0010cee0(int);
void cam_getViewOffsetAndScale(float *, float *, float *);
void gfx_drawDirectColorQuadCallback(P31bda0 *);

#ifdef __MWERKS__
/* dead-stripped stand-in: the original file compiled double code before this function, which changes its register allocation;
 * the linker dropped it as unreferenced (scripts/dstrip.py, docs/TOOLS.md "Dead-stripped functions") */
static int dstrip_isNegative(double x)
{
    return x < 0;
}
#endif

/* gfx_drawDirectColorQuadCallback 0x31BDA0, 1904 bytes */
/* desc: Draw-queue callback that draws a quad from a square 32-bit texture of 256, 128 or 64 pixels, darkening it while the screen
 * darken flag is set. */
void gfx_drawDirectColorQuadCallback(P31bda0 *p)
{
    int c;
    int r;
    int v0;
    int g;
    float fa;
    int u0;
    int v1;
    int w;
    int x0;
    int x1;
    float fb;
    int u1;
    int size[5] = {0, 0, 256, 128, 64};
    int y0;
    unsigned int a;
    int y1;
    unsigned int b;
    signed char *px;
    float fc;
    V31b310 *v;
    w = size[p->n];
    v = p->v;
    px = p->px;
    c = v->col;
    a = (c & 0xFF000000) >> 24;
    r = (c & 0xFF0000) >> 16;
    g = (c & 0xFF00) >> 8;
    b = c & 0xFF;
    a = (int)(a + 1) >> 1;
    r = (int)(r + 1) >> 1;
    g = (int)(g + 1) >> 1;
    b = (int)(b + 1) >> 1;
    if (g_9bd9c8 & 2) {
        r = g = b = (int)((1.0 - g_9bd9c0) * 128.0);
    }
    cam_getViewOffsetAndScale(&fa, &fb, &fc);
    if (fc < 0.999f) {
        x0 = (v[0].x - 0.1) * 16.0;
        x1 = (v[3].x + 0.1) * 16.0;
        y0 = (v[0].y - 0.1) * 16.0;
        y1 = (v[3].y + 0.1) * 16.0;
    } else {
        x0 = v[0].x * 16.0f;
        x1 = v[3].x * 16.0f;
        y0 = v[0].y * 16.0f;
        y1 = v[3].y * 16.0f;
    }
    u0 = v[0].u * w;
    u1 = v[3].u * w;
    v0 = v[0].v * w;
    v1 = v[3].v * w;
    if (px != g_1da4790) {
        FUN_001014c8(g_70000060, 0x3480, 4, 0, 0, 0, w, w);
        FUN_0010cee0(0);
        FUN_001017f0(g_70000060, px);
        FUN_00101150(0, 0);
        g_1da4790 = px;
    }
    g_1dc0370 = g_700000d0;
    ((unsigned long *)g_1dc0370)[0] = (unsigned long)4 | (unsigned long)0x10000000 << 32;
    ((unsigned long *)g_1dc0370)[1] = 0xE;
    ((unsigned long *)g_1dc0370)[2] = 0;
    ((unsigned long *)g_1dc0370)[3] = 0x3F;
    g_1dc0370 += 8;
    ((unsigned long *)g_1dc0370)[0] = (unsigned long)0x3480 | (unsigned long)4 << 14 | (unsigned long)0 << 20 | (unsigned long)gfx_texSizeLog2(w) << 26 |
                             (unsigned long)gfx_texSizeLog2(w) << 30 | (unsigned long)1 << 34 | (unsigned long)0 << 35 | (unsigned long)0 << 37 | (unsigned long)0 << 51 |
                             (unsigned long)0 << 55 | (unsigned long)0 << 56 | (unsigned long)1 << 61;
    ((unsigned long *)g_1dc0370)[1] = 6;
    ((unsigned long *)g_1dc0370)[2] = 0;
    ((unsigned long *)g_1dc0370)[3] = 0x14;
    ((unsigned long *)g_1dc0370)[4] = 5;
    ((unsigned long *)g_1dc0370)[5] = 8;
    ((unsigned long *)g_1dc0370)[6] = (unsigned long)0x8001 | (unsigned long)0x60AB4000 << 32;
    ((unsigned long *)g_1dc0370)[7] = 0x513513;
    g_1dc0370 += 16;
    g_1dc0370[0] = u0 * 16;
    g_1dc0370[1] = v0 * 16;
    g_1dc0370[2] = 0;
    g_1dc0370[3] = 0;
    g_1dc0370 += 4;
    g_1dc0370[0] = r;
    g_1dc0370[1] = g;
    g_1dc0370[2] = b;
    g_1dc0370[3] = a;
    g_1dc0370 += 4;
    g_1dc0370[0] = x0 + 0x8000;
    g_1dc0370[1] = g_9cb280 ? (((int)((unsigned int)y0 + 0x8000) - 0x8000) * 448 / 480 + 0x8000) & ~0xF : y0 + 0x8000;
    g_1dc0370[2] = -0x57CD;
    g_1dc0370[3] = 0;
    g_1dc0370 += 4;
    g_1dc0370[0] = u1 * 16;
    g_1dc0370[1] = v1 * 16;
    g_1dc0370[2] = 0;
    g_1dc0370[3] = 0;
    g_1dc0370 += 4;
    g_1dc0370[0] = r;
    g_1dc0370[1] = g;
    g_1dc0370[2] = b;
    g_1dc0370[3] = a;
    g_1dc0370 += 4;
    g_1dc0370[0] = x1 + 0x8000;
    g_1dc0370[1] = g_9cb280 ? (((int)((unsigned int)y1 + 0x8000) - 0x8000) * 448 / 480 + 0x8000) : y1 + 0x8000;
    g_1dc0370[2] = -0x57CD;
    g_1dc0370[3] = 0;
    g_1dc0370 += 4;
    *(s128_1A0F90 *)g_700000c0 = 0;
    g_700000c0[0] = 0x1000000C;
    *(s128_1A0F90 *)g_70000190 = 0;
    g_70000190[0] = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, g_700000c0);
    while (EE_HW_R32(D2_CHCR) & 0x100)
        ;
}
