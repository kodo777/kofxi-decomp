/* NON-MATCHING best attempt: best 81.7%: struct-pass retry (2 checks): dropped the dead flags local, g_1dfbf0c store through the g_1dfbed2 symbol (+0x3a, gives the target's ed2 reload), volatile-cast read of g_1dfbee4 after the f15 store with ee4 = f | 0x400; ee4 |= 0x40 (two oris kept, size now equal). Left: store/li scheduling of f16/ee8/f0a and the f0c base (ours addiu %lo(ed2+0x3a) CSE) */
#include "symbols.h"

/* FUN_003552c0 0x3552C0, 304 bytes */
int FUN_003552c0(void)
{
    unsigned char st = g_1dfbed2;
    unsigned int f;

    switch (st) {
    case 0:
        g_1dfbf15 = 7;
        f = *(volatile unsigned int *)&g_1dfbee4;
        g_1dfbf16 = 4;
        g_1dfbee8 = 8;
        g_1dfbf0a = 30;
        g_1dfbee4 = f | 0x400;
        g_1dfbee4 |= 0x40;
        g_1dfbf14 = 0x8F;
        ((unsigned short *)((char *)&g_1dfbed2 + 0x3a))[g_9e9720] = 22;
        g_1dfbed2 = g_1dfbed2 + 1;
        break;
    case 1:
        if (g_sceneId == 0x303) {
            g_1dfbed2 = st + 1;
        }
        break;
    case 2:
        if (g_1d4d918 & 0x40000) {
            g_1dfbf02 = 0x100;
            return 1;
        }
        if (g_1d4d918 & 0x80) {
            return 2;
        }
        break;
    default:
        break;
    }
    return 0;
}
