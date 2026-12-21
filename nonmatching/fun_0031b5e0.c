/* NON-MATCHING best attempt: best 85.4%: ours 12 words short. Target keeps p=o+16 in s1, tex s2, tex2 s3, y0/y1 s5/s4, x0/x1 in sw slots 0xf0/0x100, colour r/g/b in s0/s6/s7 and a in sw 0xe0; u0/v0/u1/v1 (4.0*f via dptoul) spilled as sq/lq 16-byte slots 0xa0-0xd0. Ours puts p in s5 and allocates differently. Tried: __int128 for u/v (80.9%, needs (int) cast), long (81.0%), a as int cast so srl+sra match. Table 0x4037b0 is int[] (g_4037b0, lh for size and lw into the packet, shared with 0x316bb0). Same spill problem as sibling 0x31bda0. */
#include "symbols.h"
#include "ee_hw.h"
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

void FUN_0031b5e0(O31b *o)
{
    P31b *p = &o->p;
    int col;
    int r, g, b, a;
    int x0, y0, x1, y1;
    int u0, v0, u1, v1;
    int c1, c2;
    float d;
    int tex, tex2, idx;
    int *t;
    long *q;

    tex = o->tex;
    tex2 = o->tex2;
    col = *(int *)((char *)o + 36);
    a = ((int)((unsigned)(col & 0xff000000) >> 24) + 1) >> 1;
    r = (((col & 0xff0000) >> 16) + 1) >> 1;
    g = (((col & 0xff00) >> 8) + 1) >> 1;
    b = ((col & 0xff) + 1) >> 1;
    if (g_9bd9c8 & 2)
        b = g = r = (unsigned int)(128.0 * (1.0 - *(float *)&g_9bd9c0));
    FUN_003034b0(&c1, &c2, &d);
    if (d < 0.999f) {
        x0 = (unsigned int)(16.0 * (p->f0 - 0.1));
        x1 = (unsigned int)(16.0 * (0.1 + p->f54));
        y0 = (unsigned int)(16.0 * (p->f4 - 0.1));
        y1 = (unsigned int)(16.0 * (0.1 + p->f58));
    } else {
        y0 = (int)(16.0f * p->f4);
        x0 = (int)(16.0f * p->f0);
        x1 = (int)(16.0f * p->f54);
        y1 = (int)(16.0f * p->f58);
    }
    u0 = (unsigned int)(4.0 * p->fc);
    u1 = (unsigned int)(4.0 * p->f60);
    v0 = (unsigned int)(4.0 * p->f10);
    v1 = (unsigned int)(4.0 * p->f64);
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
    q = (long *)g_700000d0;
    g_1dc0370 = (int *)q;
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
    t = g_1dc0370;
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
    g_1dc0370[1] = g_9cb280 ? (((y0 + 0x7fff + 1) - 0x8000) * 448 / 480 + 0x7fff + 1) & ~15 : y0 + 0x7fff + 1;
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
    g_1dc0370[1] = g_9cb280 ? ((y1 + 0x7fff + 1) - 0x8000) * 448 / 480 + 0x7fff + 1 : y1 + 0x7fff + 1;
    g_1dc0370[2] = -0x57cd;
    g_1dc0370[3] = 0;
    *(__int128 *)0x70000190 = 0;
    *(int *)0x70000190 = 0x70000000;
    g_700000c0 = 0;
    *(int *)0x700000c0 = 0x1000000c;
    g_1dc0370 += 4;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_700000c0);
    while (EE_HW_R32(D2_CHCR) & 0x100)
        ;
}
