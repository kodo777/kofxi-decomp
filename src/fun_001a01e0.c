#include "symbols.h"

/* side_resetSlot 0x1A01E0, 544 bytes */
/* desc: Clears and reinitialises the per-side state fields of g_sides[slot] to defaults. */
void side_resetSlot(int slot)
{
    Side *p = &g_sides[slot];
    unsigned char *c = (unsigned char *)p;
    int i;
    unsigned char *a;
    int *q;
    int j;
    int *r;

    p->b00 = 0;
    p->b01 = 0;
    p->b02 = 0;
    p->b03 = 0;
    p->b04 = 0xFF;
    p->b06 = 0xFF;
    p->b07 = 0;
    p->b08 = 0;
    p->b09 = 0;
    p->flags0c = 0;
    *(unsigned char *)(c + 0x10) = 0;
    p->h12 = 0;
    p->h16 = 0;
    *(unsigned short *)(c + 0x18) = 0;
    *(unsigned short *)(c + 0x1a) = 0;
    p->i44 = 0;
    *(int *)(c + 0x48) = 0;
    *(int *)(c + 0x4c) = 0;
    p->b50 = 0;
    p->b05 = 3;
    p->b2b = 0;
    p->w64[0] = 0;
    p->w64[1] = 0;
    p->h1c = 0;
    p->h1e = 0;
    p->h20 = 0;
    p->h22 = 0;
    p->h24 = 0;
    p->h26 = 0;
    a = c;
    q = (int *)c;
    for (i = 0; i < 3; i++) {
        a[0x14c] = 0xFF;
        a[0x14d] = 0xFF;
        a[0x14e] = 0xFF;
        a[0x14f] = 0xFF;
        a[0x150] = 0xFF;
        a[0x151] = 0xFF;
        a[0x152] = 0xFF;
        a[0x153] = 0xFF;
        *(short *)(a + 0x154) = 0;
        *(short *)(a + 0x156) = 0;
        *(short *)(a + 0x158) = -1;
        *(short *)(a + 0x15a) = -1;
        a[0x15c] = 0xFF;
        a[0x15d] = 0xFF;
        *(int *)(a + 0x160) = 0;
        a[0x164] = 0;
        a[0x165] = 0;
        *(short *)(a + 0x166) = 0;
        *(short *)(a + 0x168) = 0;
        (c + i)[0x28] = 0xFF;
        a += 0x20;
        q[0x6c / 4] = 0;
        q[0x78 / 4] = 0;
        q[0x140 / 4] = 0;
        q++;
    }
    j = 0;
    *(int *)(c + 0x90) = 0;
    *(int *)(c + 0xa8) = 0;
    r = (int *)c;
    *(int *)(c + 0x94) = 0;
    *(int *)(c + 0xac) = 0;
    *(int *)(c + 0x98) = 0;
    *(int *)(c + 0xb0) = 0;
    *(int *)(c + 0x9c) = 0;
    *(int *)(c + 0xb4) = 0;
    *(int *)(c + 0xa0) = 0;
    *(int *)(c + 0xb8) = 0;
    *(int *)(c + 0xa4) = 0;
    *(int *)(c + 0xbc) = 0;
    for (; j < 16; j += 8) {
        r[0xc0 / 4] = 0;
        r[0x100 / 4] = 0;
        r[0xc4 / 4] = 0;
        r[0x104 / 4] = 0;
        r[0xc8 / 4] = 0;
        r[0x108 / 4] = 0;
        r[0xcc / 4] = 0;
        r[0x10c / 4] = 0;
        r[0xd0 / 4] = 0;
        r[0x110 / 4] = 0;
        r[0xd4 / 4] = 0;
        r[0x114 / 4] = 0;
        r[0xd8 / 4] = 0;
        r[0x118 / 4] = 0;
        r[0xdc / 4] = 0;
        r[0x11c / 4] = 0;
        r += 8;
    }
    p->i38 = 0;
    c[0x40] = 0;
    p->i3c = 0;
    c[0x41] = 0;
    side_clearBonusCounters(slot);
    side_clearDamageHistory(slot);
    c[0x242] = 0;
    *(int *)(c + 0x244) = 0;
    if (g_settings.playStyle == 1 || g_settings.playStyle == 3)
        p->b05 = 1;
}
