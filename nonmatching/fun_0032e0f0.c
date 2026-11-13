/* NON-MATCHING best attempt: best 53.1%: target keeps packet base in t4 (lui/addiu t4=g_1dde510, all stores 0x..(t4)) because args a0-a7 occupy regs; ours folds each store to its own lui/%lo (struct, (T*)0x1dde510 cast, char* offsets all fold). 12-arg fn (a0-a7 + 4 stack). Tried struct member, local ptr to &g, literal ptr cast, char* byte offsets; unsolved how to force base reg */
#include "symbols.h"

extern char g_1dde510[];
extern int g_1dde500[4];
extern int g_1dde5d0[4];

/* FUN_0032e0f0 0x32E0F0, 624 bytes */
void FUN_0032e0f0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11)
{
    char *b = g_1dde510;
    *(int *)(b + 0x80) = a0 * 16 + 0x6c00;
    *(int *)(b + 0x60) = a4;
    *(long long *)(b + 0x0) = 0x1000000000000004LL;
    *(long long *)(b + 0x8) = 14;
    *(int *)(b + 0x64) = a5;
    *(long long *)(b + 0x18) = 0x3f;
    *(long long *)(b + 0x10) = 0;
    *(int *)(b + 0x68) = 0;
    *(int *)(b + 0x6c) = 0;
    *(int *)(b + 0x70) = a8;
    *(long long *)(b + 0x28) = 6;
    *(long long *)(b + 0x20) = 0x2007d00665423480LL;
    *(long long *)(b + 0x30) = 0x60;
    *(long long *)(b + 0x38) = 20;
    *(long long *)(b + 0x40) = 5;
    *(long long *)(b + 0x48) = 8;
    *(int *)(b + 0x74) = a9;
    *(long long *)(b + 0x50) = 0x60ab400000008001LL;
    *(long long *)(b + 0x58) = 0x513513LL;
    *(int *)(b + 0x78) = a10;
    *(int *)(b + 0x7c) = a11;
    if (g_9cb280) {
        *(int *)(b + 0x84) = (((a1 * 16 + 0x7000 - 0x8000) * 0x1c0) / 480 + 0x8000) & -16;
    } else {
        *(int *)(b + 0x84) = a1 * 16 + 0x7000;
    }
    *(int *)(b + 0xac) = a11;
    *(int *)(b + 0x90) = a6;
    *(int *)(b + 0x94) = a7;
    *(int *)(b + 0x88) = -0x57cd;
    *(int *)(b + 0xa0) = a8;
    *(int *)(b + 0xa4) = a9;
    *(int *)(b + 0xa8) = a10;
    *(int *)(b + 0xb0) = a2 * 16 + 0x6c00;
    *(int *)(b + 0x8c) = 0;
    *(int *)(b + 0x98) = 0;
    *(int *)(b + 0x9c) = 0;
    if (g_9cb280) {
        *(int *)(b + 0xb4) = (((a3 * 16 + 0x7000 - 0x8000) * 0x1c0) / 480 + 0x8000) & -16;
    } else {
        *(int *)(b + 0xb4) = a3 * 16 + 0x7000;
    }
    *(int *)(b + 0xb8) = -0x57cd;
    *(int *)(b + 0xbc) = 0;
    g_1dde500[0] = 0;
    g_1dde500[0] = 0x1000000c;
    g_1dde5d0[0] = 0;
    g_1dde5d0[0] = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, g_1dde500);
    while (*(volatile unsigned int *)0x1000a000 & 0x100) {}
}
