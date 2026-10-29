/* NON-MATCHING best attempt: 98.0% (was 95.7%), same size now: FUN_0019fe60 takes one arg (the 0xFF in a1 is just left over, so the extra li a1,255 is gone); p = (unsigned char *)&g_sides[n]; ff local dropped; i/a2/a3 initialised just before the member loop fixed the n*0x248 sll order. Remaining: loop counter i in a2 vs target a4(reg 8), int pointer a2 in a4 vs target a2. Tried all orders of the three inits; next lever: rewrite with Side/SideMember members. */
#include "symbols.h"

extern void FUN_0019fe60(int);
extern void FUN_0019ff00(int);

typedef struct Sub {
    unsigned char b[0x14C];
} Sub;

/* FUN_0019ffc0 0x19FFC0, 544 bytes */
void FUN_0019ffc0(int n)
{
    unsigned char *p = (unsigned char *)&g_sides[n];
    unsigned char *a3;
    int *a2;
    int *v1;
    int i;
    int j;

    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0xFF;
    p[6] = 0xFF;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    *(int *)(p + 0xC) = 0;
    p[0x10] = 0;
    *(unsigned short *)(p + 0x12) = 0;
    *(unsigned short *)(p + 0x14) = 0;
    *(unsigned short *)(p + 0x16) = 0;
    *(unsigned short *)(p + 0x18) = 0;
    *(unsigned short *)(p + 0x1A) = 0;
    *(int *)(p + 0x44) = 0;
    *(int *)(p + 0x48) = 0;
    *(int *)(p + 0x4C) = 0;
    p[0x50] = 0;
    p[5] = 3;
    p[0x2B] = 0;
    *(int *)(p + 0x64) = 0;
    *(int *)(p + 0x68) = 0;
    *(unsigned short *)(p + 0x1C) = 0;
    *(unsigned short *)(p + 0x1E) = 0;
    *(unsigned short *)(p + 0x20) = 0;
    *(unsigned short *)(p + 0x22) = 0;
    *(unsigned short *)(p + 0x24) = 0;
    *(unsigned short *)(p + 0x26) = 0;
    i = 0;
    a2 = (int *)p;
    a3 = p;
    do {
        a3[0x14C] = 0xFF;
        a3[0x14D] = 0xFF;
        a3[0x14E] = 0xFF;
        a3[0x14F] = 0xFF;
        a3[0x150] = 0xFF;
        a3[0x151] = 0xFF;
        a3[0x152] = 0xFF;
        a3[0x153] = 0xFF;
        *(unsigned short *)(a3 + 0x154) = 0;
        *(unsigned short *)(a3 + 0x156) = 0;
        *(short *)(a3 + 0x158) = -1;
        *(short *)(a3 + 0x15A) = -1;
        a3[0x15C] = 0xFF;
        a3[0x15D] = 0xFF;
        *(int *)(a3 + 0x160) = 0;
        a3[0x164] = 0;
        a3[0x165] = 0;
        *(unsigned short *)(a3 + 0x166) = 0;
        *(unsigned short *)(a3 + 0x168) = 0;
        (p + i)[0x28] = 0xFF;
        i++;
        a3 += 0x20;
        a2[0x6C / 4] = 0;
        a2[0x78 / 4] = 0;
        a2[0x140 / 4] = 0;
        a2++;
    } while (i < 3);
    *(int *)(p + 0x90) = 0;
    j = 0;
    *(int *)(p + 0xA8) = 0;
    v1 = (int *)p;
    *(int *)(p + 0x94) = 0;
    *(int *)(p + 0xAC) = 0;
    *(int *)(p + 0x98) = 0;
    *(int *)(p + 0xB0) = 0;
    *(int *)(p + 0x9C) = 0;
    *(int *)(p + 0xB4) = 0;
    *(int *)(p + 0xA0) = 0;
    *(int *)(p + 0xB8) = 0;
    *(int *)(p + 0xA4) = 0;
    *(int *)(p + 0xBC) = 0;
    do {
        v1[0xC0 / 4] = 0;
        j += 8;
        v1[0x100 / 4] = 0;
        v1[0xC4 / 4] = 0;
        v1[0x104 / 4] = 0;
        v1[0xC8 / 4] = 0;
        v1[0x108 / 4] = 0;
        v1[0xCC / 4] = 0;
        v1[0x10C / 4] = 0;
        v1[0xD0 / 4] = 0;
        v1[0x110 / 4] = 0;
        v1[0xD4 / 4] = 0;
        v1[0x114 / 4] = 0;
        v1[0xD8 / 4] = 0;
        v1[0x118 / 4] = 0;
        v1[0xDC / 4] = 0;
        v1[0x11C / 4] = 0;
        v1 += 8;
    } while (j < 16);
    *(int *)(p + 0x38) = 0;
    p[0x40] = 0;
    *(int *)(p + 0x3C) = 0;
    p[0x41] = 0;
    FUN_0019fe60(n);
    FUN_0019ff00(n);
    p[0x242] = 0;
    *(int *)(p + 0x244) = 0;
    if (g_settings.playStyle == 1 || g_settings.playStyle == 3) {
        p[5] = 1;
    }
}
