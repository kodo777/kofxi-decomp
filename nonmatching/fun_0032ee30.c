/* NON-MATCHING best attempt: best 79.8%: (was 56.2%) struct S510 extern via 'register char *b' + opt_optimizecontrolflow off pragma + raw x=a1*16+0x7000 kept as a variable for the 3rd/4th scale (target's t8/a1 reuse) + do{}while tail (fixes the extra beqz under the pragma); left: register allocation: target base t7, a8..a10 in t6/t5/t4 with a10/a11 loaded late, s0 spill in 1st CV and 32-byte frame; ours base t4, stack args t8/t7/t6 loaded up front, no s0. b declared after locals gave 78.0% (base a0), register on b/x 79.8% */
/* FUN_0032ee30: GS packet builder at 0x1dde510 (group B) */
#include "symbols.h"

struct S510 { long long q[48]; };
extern struct S510 g_1dde510;
extern __int128 g_1dde500;
extern __int128 g_1dde690;

#define Q(off) (*(long long *)(b + (off)))
#define W(off) (*(int *)(b + (off)))
#define CV(v) (((((v) - 0x8000) * 448) / 480 + 0x7fff + 1) & ~0xF)

#pragma push
#pragma opt_optimizecontrolflow off
/* FUN_0032ee30 0x32EE30, 1056 bytes */
void FUN_0032ee30(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, int a10, int a11)
{
    register char *b = (char *)&g_1dde510;
    int u;
    register int x;
    int y;
    int v;
    int w;
    int s;
    u = a0 * 16 + 0x6C00;
    Q(0x00) = 0x1000000000000004LL;
    Q(0x08) = 14;
    Q(0x10) = 0;
    Q(0x18) = 63;
    Q(0x30) = 0;
    W(0x60) = a4;
    W(0x64) = a5;
    W(0x68) = 0;
    W(0x6C) = 0;
    Q(0x28) = 6;
    Q(0x20) = 0x2007D00665423480LL;
    Q(0x38) = 20;
    W(0x80) = u;
    Q(0x40) = 5;
    W(0x70) = a8;
    Q(0x48) = 8;
    W(0x74) = a9;
    Q(0x50) = 0x60AB400000008001LL;
    Q(0x58) = 0x513513LL;
    W(0x78) = a10;
    W(0x7C) = a11;
    if (g_9cb280) {
        x = a1 * 16 + 0x7000;
        v = CV(x);
    } else {
        x = a1 * 16 + 0x7000;
        v = x;
    }
    W(0xAC) = a11;
    W(0x84) = v;
    W(0x88) = -22477;
    W(0x8C) = 0;
    W(0x90) = a6;
    W(0x94) = a7;
    W(0x98) = 0;
    W(0x9C) = 0;
    W(0xA0) = a8;
    W(0xA4) = a9;
    W(0xA8) = a10;
    W(0xB0) = v = a2 * 16 + 0x6C00;
    if (g_9cb280) {
        y = a3 * 16 + 0x7000;
        w = CV(y);
    } else {
        y = a3 * 16 + 0x7000;
        w = y;
    }
    W(0xB4) = w;
    W(0x120) = a4;
    W(0xB8) = -22477;
    W(0x124) = a5;
    W(0xBC) = 0;
    Q(0xD0) = 0;
    W(0x128) = 0;
    Q(0xC0) = 0x1000000000000004LL;
    W(0x12C) = 0;
    Q(0xC8) = 14;
    W(0x130) = a8;
    Q(0xD8) = 63;
    W(0x134) = a9;
    W(0x138) = a10;
    Q(0xE0) = 0x2007D00665423480LL;
    Q(0xE8) = 6;
    Q(0xF0) = 96;
    Q(0xF8) = 20;
    Q(0x100) = 5;
    Q(0x108) = 8;
    Q(0x110) = 0x60AB400000008001LL;
    Q(0x118) = 0x513513LL;
    s = (a11 << 5) / 128;
    W(0x140) = u;
    W(0x13C) = s;
    if (g_9cb280) {
        x = CV(x);
    }
    W(0x16C) = s;
    W(0x148) = -22477;
    W(0x144) = x;
    W(0x150) = a6;
    W(0x154) = a7;
    W(0x160) = a8;
    W(0x164) = a9;
    W(0x168) = a10;
    W(0x170) = v;
    W(0x14C) = 0;
    W(0x158) = 0;
    W(0x15C) = 0;
    if (g_9cb280) {
        y = CV(y);
    }
    W(0x178) = -22477;
    g_1dde500 = 0;
    *(int *)&g_1dde500 = 0x10000018;
    g_1dde690 = 0;
    W(0x174) = y;
    W(0x17C) = 0;
    *(int *)&g_1dde690 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1dde500);
    do {
    } while (g_1000a000 & 0x100);
}
#pragma pop
