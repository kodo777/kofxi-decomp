/* NON-MATCHING best attempt: best 79.6%: 2026-12-14 Opus: rewrote as typed struct Spr{long long reg[12]; Vtx v[2] (u,v,u2,v2 / r,g,b,a / x,y,z,w ints)} x2 at g_1dde510, accessed through Spr *s = (Spr *)&g_1dde510 (base stays in a register; plain s = g_1dde510 array decay folds to per-member lui/%lo: 67.6%), y via ternary macro CONV(p1*16+0x7000) re-evaluated per use: 79.6% (was 66.5%). Hoisting x0/y0/x1/y1 into locals: 75.2% (worse). Remaining: frame 16 vs 32 (target spills s0 for the first conv temp), target keeps the 0x7000-added y in t8 and does -0x8000 separately (ours folds to p1*16-0x1000), store interleaving differs (target sw 0x80 before 0x70, sd 0x28 before 0x20), p10 kept in t4 and p11 loaded late into v0. Next: make y computed before the branch but not folded (e.g. inline function conv(int y) taking the value), try source order with x/y stores before rgba */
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

/* FUN_0032e5e0 0x32E5E0, 1072 bytes */
void FUN_0032e5e0(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int p10, int p11)
{
    Spr *s = (Spr *)&g_1dde510;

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
    s[0].v[0].y = CONV(p1 * 16 + 0x7000);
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
    s[0].v[1].y = CONV(p3 * 16 + 0x7000);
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
    s[1].v[0].y = CONV(p1 * 16 + 0x7000);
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
    s[1].v[1].y = CONV(p3 * 16 + 0x7000);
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
