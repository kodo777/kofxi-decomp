/* NON-MATCHING best attempt: best 66.5% (earlier attempt, see git history before 2026-11-26; this file is the 62.5% inline-conv version with the __int128 tag fix): 2026-11-26 Opus: g_1dde500/g_1dde690 must be __int128 (target does sq zero + sw 0x10000018 / sq zero + sw 0x70000000, saved attempt lacks both, add them). #pragma schedule off is NOT the original (49.2%: leaves nops in delay slots the target fills). static inline conv() helper + __int128 fix + single s=p11*96/128: 62.5%. volatile long long/int casts through char *b: identical 62.5% (no effect). Target keeps all 0x1dde510 stores in exact source order (ours reorders sd 0x10/0x30 ahead) and loads p10/p11 from stack late, p11 reloaded for *96/128; still frame 16 vs 32 (no s0). Next: a real volatile struct global with members (not casts), or separate per-field globals */
#include "symbols.h"

struct S510 { long long q[48]; };
extern struct S510 g_1dde510;
extern __int128 g_1dde500;
extern __int128 g_1dde690;

#define Q(o) (*(volatile long long *)(b + (o)))
#define W(o) (*(volatile int *)(b + (o)))

static inline int conv(int v)
{
    if (g_9cb280)
        v = (((v - 0x8000) * 448) / 480 + 0x7fff + 1) & ~0xF;
    return v;
}

/* FUN_0032e5e0 0x32E5E0, 1072 bytes */
void FUN_0032e5e0(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int p10, int p11)
{
    char *b = (char *)&g_1dde510;
    int a, c, e, h, s;
    a = p0 * 16 + 0x6c00;
    Q(0) = 4LL | (0x10000000LL << 32);
    Q(8) = 14;
    Q(0x10) = 0;
    Q(0x18) = 63;
    Q(0x30) = 0;
    W(0x60) = p4;
    W(0x64) = p5;
    W(0x68) = 0;
    W(0x6c) = 0;
    Q(0x28) = 6;
    Q(0x20) = 0x65423480LL | (0x2007d006LL << 32);
    Q(0x38) = 20;
    W(0x80) = a;
    Q(0x40) = 5;
    W(0x70) = p8;
    Q(0x48) = 8;
    W(0x74) = p9;
    Q(0x50) = 0x8001LL | (0x60ab4000LL << 32);
    Q(0x58) = 0x513513;
    W(0x78) = p10;
    W(0x7c) = p11;
    c = p1 * 16 + 0x7000;
    W(0xac) = p11;
    W(0x84) = conv(c);
    W(0x88) = -22477;
    e = p2 * 16 + 0x6c00;
    W(0x8c) = 0;
    W(0x90) = p6;
    W(0x94) = p7;
    W(0x98) = 0;
    W(0x9c) = 0;
    W(0xa0) = p8;
    W(0xa4) = p9;
    W(0xa8) = p10;
    W(0xb0) = e;
    h = p3 * 16 + 0x7000;
    W(0xb4) = conv(h);
    W(0x120) = p4;
    W(0xb8) = -22477;
    W(0x124) = p5;
    W(0xbc) = 0;
    Q(0xd0) = 0;
    W(0x128) = 0;
    Q(0xc0) = 4LL | (0x10000000LL << 32);
    W(0x12c) = 0;
    Q(0xc8) = 14;
    W(0x130) = p8;
    Q(0xd8) = 63;
    W(0x134) = p9;
    W(0x138) = p10;
    Q(0xe0) = 0x65423480LL | (0x2007d006LL << 32);
    Q(0xe8) = 6;
    Q(0xf0) = 96;
    Q(0xf8) = 20;
    Q(0x100) = 5;
    Q(0x108) = 8;
    Q(0x110) = 0x8001LL | (0x60ab4000LL << 32);
    Q(0x118) = 0x513513;
    s = p11 * 96 / 128;
    W(0x13c) = s;
    W(0x140) = a;
    W(0x16c) = s;
    W(0x148) = -22477;
    W(0x144) = conv(c);
    W(0x150) = p6;
    W(0x154) = p7;
    W(0x160) = p8;
    W(0x164) = p9;
    W(0x168) = p10;
    W(0x170) = e;
    W(0x14c) = 0;
    W(0x158) = 0;
    W(0x15c) = 0;
    W(0x178) = -22477;
    g_1dde500 = 0;
    *(int *)&g_1dde500 = 0x10000018;
    g_1dde690 = 0;
    W(0x174) = conv(h);
    W(0x17c) = 0;
    *(int *)&g_1dde690 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1dde500);
    while (g_1000a000 & 0x100)
        ;
}
