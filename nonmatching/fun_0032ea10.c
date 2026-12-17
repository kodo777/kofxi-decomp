/* NON-MATCHING best attempt: best 73.5%: CONV as a MACRO with the assignment as its argument, W(0x84)=CONV(y0=a1*16+0x7000) (ternary, y0 recomputed in both arms = target's first-half shape), and the second-half ones as in-place 'if(g_9cb280) y0=scale(y0); W(0x144)=y0;' 68.0->73.5% (branches now match); pragmas (opt_common_subs/propagation off, branchlessexpensivethandiv on) still needed (without: 67.9%, 1136 bytes); x0 computed in place into a0 = no change. Remaining: prologue order (ours puts lui 0x1000/dsll32 first, base in a0 not t7) and a8-a11 stack loads: target loads a10/a11 late (after sd 0x58) and RELOADS a11 from 56(sp) for h=(a11<<6)/128, i.e. a11's range is split under pressure (s0 used in first conv branch); ours holds a8..a11 in t5-t8 for the whole function. next: steer a11 reload (separate expression/local for h, or read the stack arg via a second param-like path), then colorsolve on the prologue temps */
#include "symbols.h"

extern char g_1dde510[];
extern __int128 g_1dde500;
extern __int128 g_1dde690;

#define Q(off) (*(long long *)(p + (off)))
#define W(off) (*(int *)(p + (off)))
#define CONV(v) (g_9cb280 ? ((((v) - 0x8000) * 0x1C0 / 480 + 0x8000) & ~0xF) : (v))
#define SCALE(v) if (g_9cb280) { v = (((v) - 0x8000) * 0x1C0 / 480 + 0x8000) & ~0xF; }

inline int conv(int v)
{
    if (g_9cb280) {
        v = ((v - 0x8000) * 0x1C0 / 480 + 0x8000) & ~0xF;
    }
    return v;
}

#pragma push
#pragma opt_branchlessexpensivethandiv on
#pragma opt_propagation off
#pragma opt_common_subs off
/* FUN_0032ea10 0x32EA10, 1056 bytes */
void FUN_0032ea10(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, int a10, int a11)
{
    char *p;
    int y0;
    int x1;
    int y1;
    int h;

    a0 = a0 * 16 + 0x6C00;
    p = g_1dde510;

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
    W(0x80) = a0;
    Q(0x40) = 5;
    W(0x70) = a8;
    Q(0x48) = 8;
    W(0x74) = a9;
    Q(0x50) = 0x60AB400000008001LL;
    Q(0x58) = 0x513513LL;
    W(0x78) = a10;
    W(0x7C) = a11;
    W(0x84) = CONV(y0 = a1 * 16 + 0x7000);
    W(0xAC) = a11;
    W(0x88) = -22477;
    W(0x8C) = 0;
    W(0x90) = a6;
    W(0x94) = a7;
    W(0x98) = 0;
    W(0x9C) = 0;
    W(0xA0) = a8;
    W(0xA4) = a9;
    W(0xA8) = a10;
    W(0xB0) = x1 = a2 * 16 + 0x6C00;
    W(0xB4) = CONV(y1 = a3 * 16 + 0x7000);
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
    h = (a11 << 6) / 128;
    W(0x140) = a0;
    W(0x13C) = h;
    SCALE(y0);
    W(0x144) = y0;
    W(0x16C) = h;
    W(0x148) = -22477;
    W(0x150) = a6;
    W(0x154) = a7;
    W(0x160) = a8;
    W(0x164) = a9;
    W(0x168) = a10;
    W(0x170) = x1;
    W(0x14C) = 0;
    W(0x158) = 0;
    W(0x15C) = 0;
    SCALE(y1);
    W(0x174) = y1;
    W(0x178) = -22477;
    g_1dde500 = 0;
    *(int *)&g_1dde500 = 0x10000018;
    g_1dde690 = 0;
    W(0x17C) = 0;
    *(int *)&g_1dde690 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1dde500);
    while (g_1000a000 & 0x100) {
    }
}
#pragma pop
