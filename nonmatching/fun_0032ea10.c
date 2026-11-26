/* NON-MATCHING best attempt: best 58.7% (saved); 2026-11-26: '#pragma opt_propagation off' (with opt_branchlessexpensivethandiv on) + 'char *p = g_1dde510' finally gives the target's single lui/addiu base register with 0x..(base) stores (55.6%, 996 vs 1056 bytes), but the early locals x0=a0*16+0x6C00 etc. then pin 4 s-regs (frame 0x50) and g_9cb280 is read once into s0; next: keep opt_propagation off but write the arg*16+K expressions inline at each store (target CSEs only x0/a1-term in t8/a1) and only a11/a10 loaded once. Saved SCALE also lacked the +0x8000: correct is ((v-0x8000)*0x1C0/480+0x8000)&~0xF (addiu 32767; addiu 1). Constant base (char*)0x1DDE510 folds lo into offsets (58.6%); struct extern + (char*)&g+off gave per-store lui (40.3%) */
#include "symbols.h"

extern char g_1dde510[];
extern __int128 g_1dde500;
extern __int128 g_1dde690;

#define Q(off) (*(long long *)(p + (off)))
#define W(off) (*(int *)(p + (off)))
#define CONV(v) (g_9cb280 ? (((v) - 0x8000) * 0x1C0 / 480 + 0x8000) & ~0xF : (v))

#pragma push
#pragma opt_branchlessexpensivethandiv on
#pragma opt_propagation off
/* FUN_0032ea10 0x32EA10, 1056 bytes */
void FUN_0032ea10(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, int a10, int a11)
{
    char *p = g_1dde510;
    int x0 = a0 * 16 + 0x6C00;
    int y0 = a1 * 16 + 0x7000;
    int x1 = a2 * 16 + 0x6C00;
    int y1 = a3 * 16 + 0x7000;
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
    W(0x84) = CONV(y0);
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
    W(0xB0) = x1;
    W(0xB4) = CONV(y1);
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
