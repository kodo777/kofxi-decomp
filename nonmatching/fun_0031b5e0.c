/* NON-MATCHING best attempt: best 98.0%: only the first 48 instructions differ, 1 word short; frame, spills and the whole packet part match. Fixed: u/v scale is 512.0 (0x4080<<32), not 4.0; g_1dc0370 non-volatile + FUN_00316370 header/tail recipe; first bump t = *(int *volatile *)&g_1dc0370 then t[24] = u0*16; a/r/g/b unsigned, extracted then halved in place (a spills sw not sq); tex2, tex declared before p; r = g = b = chain; float-to-int in x0,x1,y0,y1 order. Left: (1) the target builds 1.0 in s0 before the fptodp call (dsll32 s0; move a0,s0), ours after it in a0. No change: explicit fptodp call, 1 or (double)1.0f, propagated double local, inline helper; k = 1.0; k -= f gives s0 but adds moves; a float local adds a runtime conversion. (2) colour temporaries are a2/a3/t0 in the target, a0/a1/a2 in ours, as if a0 and a1 were busy through the first block; no change: unused 2nd param, loads through arg; worse: nested colour expressions, tex or tex2 loaded after the colours. Next: permuter. Same fixes should apply to sibling 0x31bda0 */
#define g_1dc0370 g_1dc0370_symbols_h
#include "symbols.h"
#include "ee_hw.h"
#undef g_1dc0370
extern int *g_1dc0370;   /* not volatile here, as in FUN_00316370 */
void FUN_001017f0(void *li, void *image);
int FUN_00101150(int mode, int timeout);
extern void FUN_003034b0(int *, int *, float *);
extern int g_4037b0[];

typedef struct {
    float f0, f4;
    char pad8[4];
    float fc, f10;
    char pad14[0x54 - 0x14];
    float f54, f58;
    char pad5c[4];
    float f60, f64;
} P31b;

typedef struct {
    int tex;
    int tex2;
    char pad8[4];
    int idx;
    P31b p;
} O31b;

void FUN_0031b5e0(void *arg)
{
    int x0, x1, y0, y1;
    O31b *o = (O31b *)arg;
    int tex2, tex;
    P31b *p = &o->p;
    int u0, u1, v0, v1;
    unsigned int r, g, b, a;
    int col;
    int c1, c2;
    float d;
    int idx;
    int *t;
    long *q;

    tex = o->tex;
    tex2 = o->tex2;
    col = *(int *)((char *)o + 36);
    a = (unsigned)(col & 0xff000000) >> 24;
    r = (col & 0xff0000) >> 16;
    g = (col & 0xff00) >> 8;
    b = col & 0xff;
    a = (int)(a + 1) >> 1;
    r = (int)(r + 1) >> 1;
    g = (int)(g + 1) >> 1;
    b = (int)(b + 1) >> 1;
    if (g_9bd9c8 & 2)
        r = g = b = (unsigned int)(128.0 * (1.0 - *(float *)&g_9bd9c0));
    FUN_003034b0(&c1, &c2, &d);
    if (d < 0.999f) {
        x0 = (unsigned int)(16.0 * (p->f0 - 0.1));
        x1 = (unsigned int)(16.0 * (0.1 + p->f54));
        y0 = (unsigned int)(16.0 * (p->f4 - 0.1));
        y1 = (unsigned int)(16.0 * (0.1 + p->f58));
    } else {
        x0 = (int)(16.0f * p->f0);
        x1 = (int)(16.0f * p->f54);
        y0 = (int)(16.0f * p->f4);
        y1 = (int)(16.0f * p->f58);
    }
    u0 = (unsigned int)(512.0 * p->fc);
    u1 = (unsigned int)(512.0 * p->f60);
    v0 = (unsigned int)(512.0 * p->f10);
    v1 = (unsigned int)(512.0 * p->f64);
    idx = o->idx;
    if (tex != g_1da4780) {
        FUN_001014c8(g_70000000, 0x3e80, 1, 2, 0, 0, 16, 16);
        FUN_0010cee0(0);
        FUN_001017f0(g_70000000, (void *)tex);
        FUN_00101150(0, 0);
        g_1da4780 = tex;
    }
    if (tex2 != ((int *)&g_1da4790)[idx]) {
        FUN_001014c8(g_70000060, (short)g_4037b0[idx], 8, 0x13, 0, 0, 512, 512);
        FUN_0010cee0(0);
        FUN_001017f0(g_70000060, (void *)tex2);
        FUN_00101150(0, 0);
        ((int *)&g_1da4790)[idx] = tex2;
    }
    g_1dc0370 = (int *)g_700000d0;
    q = (long *)g_1dc0370;
    q[0] = 0x1000000000000004L;
    q[1] = 0xe;
    q[2] = 0;
    q[3] = 0x3f;
    q[4] = 0x2017d00665320000L | g_4037b0[idx];
    q[5] = 6;
    q[6] = 0;
    q[7] = 0x14;
    q[8] = 5;
    q[9] = 8;
    q[10] = 0x60ab400000008001L;
    q[11] = 0x513513;
    t = *(int *volatile *)&g_1dc0370;
    g_1dc0370 = t + 24;
    t[24] = u0 * 16;
    g_1dc0370[1] = v0 * 16;
    g_1dc0370[2] = 0;
    g_1dc0370[3] = 0;
    t = g_1dc0370;
    g_1dc0370 = t + 4;
    t[4] = r;
    g_1dc0370[1] = g;
    g_1dc0370[2] = b;
    g_1dc0370[3] = a;
    t = g_1dc0370;
    g_1dc0370 = t + 4;
    t[4] = x0 + 0x7fff + 1;
    g_1dc0370[1] = g_9cb280 ? ((int)(y0 + 0x7fff + 1 - 0x8000u) * 448 / 480 + 0x7fff + 1) & ~15 : y0 + 0x7fff + 1;
    g_1dc0370[2] = -0x57cd;
    g_1dc0370[3] = 0;
    t = g_1dc0370;
    g_1dc0370 = t + 4;
    t[4] = u1 * 16;
    g_1dc0370[1] = v1 * 16;
    g_1dc0370[2] = 0;
    g_1dc0370[3] = 0;
    t = g_1dc0370;
    g_1dc0370 = t + 4;
    t[4] = r;
    g_1dc0370[1] = g;
    g_1dc0370[2] = b;
    g_1dc0370[3] = a;
    t = g_1dc0370;
    g_1dc0370 = t + 4;
    t[4] = x1 + 0x7fff + 1;
    g_1dc0370[1] = g_9cb280 ? (int)(y1 + 0x7fff + 1 - 0x8000u) * 448 / 480 + 0x7fff + 1 : y1 + 0x7fff + 1;
    g_1dc0370[2] = -0x57cd;
    g_1dc0370[3] = 0;
    g_1dc0370 += 4;
    g_700000c0 = 0;
    *(int *)&g_700000c0 = 0x1000000c;
    g_70000190 = 0;
    *(int *)&g_70000190 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_700000c0);
    while (EE_HW_R32(D2_CHCR) & 0x100)
        ;
}
