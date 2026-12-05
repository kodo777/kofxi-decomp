/* NON-MATCHING best attempt: best 68.0%: '#pragma opt_common_subs off' (+propagation off, branchlessexpensivethandiv on) 55.6->66.2%; CONV as inline function conv(v){if(g_9cb280) v=...; return v;} 66.4% (target's second-half shape is exactly 'if(g) t8=scale(t8)' in place, first half both branches recompute a1*16+0x7000 into t8 => inline fn whose arg is the expression); y0/x1/y1 assigned at first use (W(0x84)=conv(y0=a1*16+0x7000), W(0xB0)=x1=...) 68.0%. Remaining: ours still hoists y0 (sll/addiu t4) to the very top before x0 and loads a10/a11 early, keeps base in a0 not t7; target computes only x0 at entry, y0 inside each branch of the first conv, a10/a11 loaded after sd 0x58. next: try conv as a macro with an if-statement block, or pass a1*16+0x7000 directly without the y0 assignment and reuse via a second expression */
#include "symbols.h"

extern char g_1dde510[];
extern __int128 g_1dde500;
extern __int128 g_1dde690;

#define Q(off) (*(long long *)(p + (off)))
#define W(off) (*(int *)(p + (off)))
#define CONV(v) conv(v)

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
    char *p = g_1dde510;
    int x0 = a0 * 16 + 0x6C00;
    int y0;
    int x1;
    int y1;
    int h;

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
    W(0x80) = x0;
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
    W(0x140) = x0;
    W(0x13C) = h;
    W(0x144) = CONV(y0);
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
    W(0x174) = CONV(y1);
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
