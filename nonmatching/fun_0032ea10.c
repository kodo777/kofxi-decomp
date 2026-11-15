/* NON-MATCHING best attempt: best 58.7%: 12-arg GS packet builder like parked 0x32e360 (args 8-11 on stack); extern char g_1dde510[] base gives per-store lui instead of target's t7 lui/addiu base, so reg alloc/store order and size (1096 vs 1056) differ; 1 attempt, same blockers as 0x32e360 */
#include "symbols.h"

extern char g_1dde510[];
extern __int128 g_1dde500;
extern __int128 g_1dde690;

#define Q(off) (*(long long *)(p + (off)))
#define W(off) (*(int *)(p + (off)))
#define SCALE(v) ((((v) * 16 + 0x7000 - 0x8000) * 0x1C0 / 480) & ~0xF)

/* FUN_0032ea10 0x32EA10, 1056 bytes */
void FUN_0032ea10(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, int a10, int a11)
{
    char *p = g_1dde510;
    int x;
    int y;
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
    W(0x80) = a0 * 16 + 0x6C00;
    Q(0x40) = 5;
    W(0x70) = a8;
    Q(0x48) = 8;
    W(0x74) = a9;
    Q(0x50) = 0x60AB400000008001LL;
    Q(0x58) = 0x513513LL;
    W(0x78) = a10;
    W(0x7C) = a11;
    if (g_9cb280) {
        x = SCALE(a1);
    } else {
        x = a1 * 16 + 0x7000;
    }
    W(0xAC) = a11;
    W(0x84) = x;
    W(0x88) = -22477;
    W(0x8C) = 0;
    W(0x90) = a6;
    W(0x94) = a7;
    W(0x98) = 0;
    W(0x9C) = 0;
    W(0xA0) = a8;
    W(0xA4) = a9;
    W(0xA8) = a10;
    W(0xB0) = a2 * 16 + 0x6C00;
    if (g_9cb280) {
        y = SCALE(a3);
    } else {
        y = a3 * 16 + 0x7000;
    }
    W(0xB4) = y;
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
    W(0x140) = a0 * 16 + 0x6C00;
    W(0x13C) = (a11 << 6) / 128;
    if (g_9cb280) {
        x = SCALE(a1);
    }
    W(0x16C) = (a11 << 6) / 128;
    W(0x148) = -22477;
    W(0x144) = x;
    W(0x150) = a6;
    W(0x154) = a7;
    W(0x160) = a8;
    W(0x164) = a9;
    W(0x168) = a10;
    W(0x170) = a2 * 16 + 0x6C00;
    W(0x14C) = 0;
    W(0x158) = 0;
    W(0x15C) = 0;
    if (g_9cb280) {
        y = SCALE(a3);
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
    while (g_1000a000 & 0x100) {
    }
}
