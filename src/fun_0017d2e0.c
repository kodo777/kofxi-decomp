#include "symbols.h"

extern unsigned short pad_getSlotInput(int a, int b);
extern unsigned short g_9bb6b0[];
extern short g_9bb6b8[];
extern short g_9bb6c0[];
extern unsigned char g_9bb6a8[];
extern unsigned short g_repeatDelayTbl[];

/* 0xfu: the unsigned constant keeps CW from reusing the caller's a & 0xf */
static inline void pad_repeat(unsigned char i, unsigned short a, unsigned char d)
{
    if (--g_9bb6b8[i] <= 0) {
        g_9bb6b8[i] = g_repeatDelayTbl[(g_9bb6a8[i] & 0x30) >> 4];
        g_9bb6b0[i] |= a & 0xfu;
        if ((d & 0xf) != 0)
            g_9bb6c0[i] = 1;
    }
}

static inline void pad_update(unsigned char i)
{
    unsigned short a = pad_getSlotInput(i, 1);
    unsigned short b = pad_getSlotInput(i, 2);
    unsigned char d;
    g_9bb6b0[i] = 0;
    if (g_9bb6c0[i] > 0)
        g_9bb6c0[i]--;
    if (g_9bb6c0[i] <= 0) {
        if ((b & 0xf) != 0) {
            g_9bb6b0[i] = b & 0xf;
            g_9bb6a8[i] = 0;
            g_9bb6b8[i] = g_repeatDelayTbl[(g_9bb6a8[i] & 0x30) >> 4];
        }
    }
    d = a & 0xf;
    if ((d & 0xf) != 0) {
        g_9bb6a8[i]++;
        if (g_9bb6a8[i] > 63)
            g_9bb6a8[i] = 63;
    } else {
        g_9bb6a8[i] = 0;
    }
    pad_repeat(i, a, d);
    g_9bb6b0[i] |= b & 0xf00;
    g_9bb6b0[i] |= a & 0x3000;
}

/* scene_NameEntryUpdateRepeatKeys 0x17D2E0 */
/* desc: Builds each side's name entry keys in g_9bb6b0 from new presses plus auto-repeat of held directions. */
void scene_NameEntryUpdateRepeatKeys(void)
{
    unsigned char i;
    for (i = 0; i < g_9bdaa0; i++) {
        pad_update(i);
    }
}
