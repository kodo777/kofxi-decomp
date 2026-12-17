/* NON-MATCHING best attempt: best 86.1%: 2026-12-16 Opus: y0/y1 locals assigned inside the macro on first use, s[0].v[0].y = CONV(y0 = p1*16+0x7000), s[1].v[0].y = CONV(y0) (same for y1/p3): 79.6->86.1%, sizes 1060 vs 1064 (only the s0 sq/lq missing), store order and -0x8000 split now match. Remaining is register allocation only: target colours p10,p9,p8 (t4,t5,t6) before the la base temp n53 (t7) and y0 (t8); ours colours the base first (t4); target also keeps p11 in v0 across the first branch (sw 0xac after it) and needs s0 in conv. Tried with no change: int a = p11 local (copy-propagated), register Spr *s. Next: permuter (all register words), or make base a non-propagated variable / give p11 a longer live range */
#include "symbols.h"

typedef struct {
    int u, v, u2, v2;
    int r, g, b, a;
    int x, y, z, w;
} Vtx;

typedef struct {
    long long reg[12];
    Vtx v[2];
} Spr;

extern Spr g_1dde510[2];
extern __int128 g_1dde500;
extern __int128 g_1dde690;

#define CONV(x) (g_9cb280 ? ((((x) - 0x8000) * 448) / 480 + 0x7fff + 1) & ~0xF : (x))

/* FUN_0032e5e0 0x32E5E0, 1072 bytes
 * 86.1%: y0/y1 assigned inside CONV(y0 = p1*16+0x7000) in the s[0] stores and reused as CONV(y0) in s[1]
 * (target keeps 0x7000-added y in t8, -0x8000 separate). Remaining: pure register allocation + missing s0 spill
 * (frame 16 vs 32): base temp n53 coloured #4 (t4) where target has p10,p9,p8 = t4,t5,t6, base t7, y0 t8;
 * target keeps p11 in v0 across branch 1 (ours reloads). `int a = p11;` and `register Spr *s`: no change. */
void FUN_0032e5e0(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int p10, int p11)
{
    Spr *s = (Spr *)&g_1dde510;
    int y0, y1;

    s[0].reg[0] = 4LL | (0x10000000LL << 32);
    s[0].reg[1] = 14;
    s[0].reg[2] = 0;
    s[0].reg[3] = 63;
    s[0].reg[4] = 0x65423480LL | (0x2007d006LL << 32);
    s[0].reg[5] = 6;
    s[0].reg[6] = 0;
    s[0].reg[7] = 20;
    s[0].reg[8] = 5;
    s[0].reg[9] = 8;
    s[0].reg[10] = 0x8001LL | (0x60ab4000LL << 32);
    s[0].reg[11] = 0x513513;
    s[0].v[0].u = p4;
    s[0].v[0].v = p5;
    s[0].v[0].u2 = 0;
    s[0].v[0].v2 = 0;
    s[0].v[0].r = p8;
    s[0].v[0].g = p9;
    s[0].v[0].b = p10;
    s[0].v[0].a = p11;
    s[0].v[0].x = p0 * 16 + 0x6c00;
    s[0].v[0].y = CONV(y0 = p1 * 16 + 0x7000);
    s[0].v[0].z = -22477;
    s[0].v[0].w = 0;
    s[0].v[1].u = p6;
    s[0].v[1].v = p7;
    s[0].v[1].u2 = 0;
    s[0].v[1].v2 = 0;
    s[0].v[1].r = p8;
    s[0].v[1].g = p9;
    s[0].v[1].b = p10;
    s[0].v[1].a = p11;
    s[0].v[1].x = p2 * 16 + 0x6c00;
    s[0].v[1].y = CONV(y1 = p3 * 16 + 0x7000);
    s[0].v[1].z = -22477;
    s[0].v[1].w = 0;

    s[1].reg[0] = 4LL | (0x10000000LL << 32);
    s[1].reg[1] = 14;
    s[1].reg[2] = 0;
    s[1].reg[3] = 63;
    s[1].reg[4] = 0x65423480LL | (0x2007d006LL << 32);
    s[1].reg[5] = 6;
    s[1].reg[6] = 96;
    s[1].reg[7] = 20;
    s[1].reg[8] = 5;
    s[1].reg[9] = 8;
    s[1].reg[10] = 0x8001LL | (0x60ab4000LL << 32);
    s[1].reg[11] = 0x513513;
    s[1].v[0].u = p4;
    s[1].v[0].v = p5;
    s[1].v[0].u2 = 0;
    s[1].v[0].v2 = 0;
    s[1].v[0].r = p8;
    s[1].v[0].g = p9;
    s[1].v[0].b = p10;
    s[1].v[0].a = p11 * 96 / 128;
    s[1].v[0].x = p0 * 16 + 0x6c00;
    s[1].v[0].y = CONV(y0);
    s[1].v[0].z = -22477;
    s[1].v[0].w = 0;
    s[1].v[1].u = p6;
    s[1].v[1].v = p7;
    s[1].v[1].u2 = 0;
    s[1].v[1].v2 = 0;
    s[1].v[1].r = p8;
    s[1].v[1].g = p9;
    s[1].v[1].b = p10;
    s[1].v[1].a = p11 * 96 / 128;
    s[1].v[1].x = p2 * 16 + 0x6c00;
    s[1].v[1].y = CONV(y1);
    s[1].v[1].z = -22477;
    s[1].v[1].w = 0;

    g_1dde500 = 0;
    *(int *)&g_1dde500 = 0x10000018;
    g_1dde690 = 0;
    *(int *)&g_1dde690 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1dde500);
    while (g_1000a000 & 0x100)
        ;
}
