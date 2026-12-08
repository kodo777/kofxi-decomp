#include "symbols.h"
typedef struct Sub {
    unsigned char b[0x14C];
} Sub;
void side_applyContinueLimit(void);
void side_clearBonusCounters(int slot);
void side_clearDamageHistory(int slot);
void side_resetRecord(int n);
void side_resetSlot(int slot);
void side_clearSlot(int slot);
void side_resetAll(void);

/* side_applyContinueLimit 0x19FDD0, 144 bytes */
/* desc: Sets the limit that a side's counter is checked against before Continue or GameOver, from a game setting. */
void side_applyContinueLimit(void)
{
    switch (g_settings.b06) {
    case 0: g_9bda18 = -1; break;
    case 1: g_9bda18 = 10; break;
    case 2: g_9bda18 = 20; break;
    case 3: g_9bda18 = 30; break;
    case 4: g_9bda18 = 1; break;
    }
}
/* desc: Zeroes the side's table of per-category counters at vec. */
void side_clearBonusCounters(int slot) {
    Side *s = &g_sides[slot];
    char *p = (char *)s;
    int i = 0;
    do {
        Side *q = (Side *)p;
        q->vec[0].a = 0; q->vec[0].b = 0; q->vec[0].c = 0;
        i += 5;
        q->vec[1].a = 0; q->vec[1].b = 0; q->vec[1].c = 0;
        q->vec[2].a = 0; q->vec[2].b = 0; q->vec[2].c = 0;
        q->vec[3].a = 0; q->vec[3].b = 0; q->vec[3].c = 0;
        q->vec[4].a = 0; q->vec[4].b = 0; q->vec[4].c = 0;
        p += 30;
    } while (i < 6);
    s->vec[i].a = 0;
    s->vec[i].b = 0;
    s->vec[i].c = 0;
}
/* side_clearDamageHistory 0x19FF00, 192 bytes */
/* desc: Zeroes the side's record area from 0x1f0 to 0x23c. */
void side_clearDamageHistory(int slot)
{
    char *p = (char *)&g_sides[slot];
    *(unsigned char *)(p + 0x23c) = 0xff;
    *(short *)(p + 0x214) = 0;
    *(int *)(p + 0x1fc) = 0;
    *(int *)(p + 0x200) = 0;
    *(int *)(p + 0x204) = 0;
    *(int *)(p + 0x208) = 0;
    *(int *)(p + 0x20c) = 0;
    *(int *)(p + 0x1f0) = 0;
    *(int *)(p + 0x1f4) = 0;
    *(int *)(p + 0x1f8) = 0;
    *(int *)(p + 0x1f4) = 0;
    *(int *)(p + 0x1f8) = 0;
    *(int *)(p + 0x1fc) = 0;
    *(int *)(p + 0x200) = 0;
    *(int *)(p + 0x204) = 0;
    *(int *)(p + 0x208) = 0;
    *(int *)(p + 0x20c) = 0;
    *(short *)(p + 0x216) = 0;
    *(short *)(p + 0x218) = 0;
    *(short *)(p + 0x21a) = 0;
    *(short *)(p + 0x21c) = 0;
    *(short *)(p + 0x21e) = 0;
    *(short *)(p + 0x220) = 0;
    *(short *)(p + 0x222) = 0;
    *(short *)(p + 0x224) = 0;
    *(short *)(p + 0x226) = 0;
    *(short *)(p + 0x228) = 0;
    *(short *)(p + 0x22a) = 0;
    *(short *)(p + 0x22c) = 0;
    *(short *)(p + 0x22e) = 0;
    *(short *)(p + 0x230) = 0;
    *(short *)(p + 0x232) = 0;
    *(short *)(p + 0x234) = 0;
    *(short *)(p + 0x236) = 0;
    *(short *)(p + 0x238) = 0;
    *(short *)(p + 0x23a) = 0;
    *(unsigned char *)(p + 0x23c) = 0;
}
/* side_resetRecord 0x19FFC0, 544 bytes */
/* desc: resets the fields of one side's record to their defaults */
void side_resetRecord(int n)
{
    int i;
    unsigned char *p = (unsigned char *)&g_sides[n];
    unsigned char *a3;
    int *v1;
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
    a3 = p;
    v1 = (int *)p;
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
        v1[0x6C / 4] = 0;
        v1[0x78 / 4] = 0;
        v1[0x140 / 4] = 0;
        v1++;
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
    side_clearBonusCounters(n);
    side_clearDamageHistory(n);
    p[0x242] = 0;
    *(int *)(p + 0x244) = 0;
    if (g_settings.playStyle == 1 || g_settings.playStyle == 3) {
        p[5] = 1;
    }
}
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
/* side_clearSlot 0x1A0400, 48 bytes */
/* desc: marks one side inactive and resets its record */
void side_clearSlot(int slot)
{
    Side *p = &g_sides[slot];
    p->b0a = 0;
    side_resetRecord(slot);
}
/* side_resetAll 0x1A0430, 128 bytes */
/* desc: clears the per-side entry state and continue count and resets all four side records */
void side_resetAll(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        g_9bdac0[i] = 0;
        g_9bdab8[i] = 0;
        g_9bda90[i] = 0;
        side_clearSlot(i);
    }
}
