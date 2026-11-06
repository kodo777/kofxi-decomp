/* NON-MATCHING best attempt: best 81.7%: struct-pass retry (2 checks): dropped the dead flags local, g_challenge.perSide store through the g_challenge.step symbol (+0x3a, gives the target's ed2 reload), volatile-cast read of g_challenge.flags after the f15 store with ee4 = f | 0x400; ee4 |= 0x40 (two oris kept, size now equal). Left: store/li scheduling of f16/ee8/f0a and the f0c base (ours addiu %lo(ed2+0x3a) CSE) */
#include "symbols.h"
#include "challenge.h"

/* FUN_003552c0 0x3552C0, 304 bytes */
int FUN_003552c0(void)
{
    unsigned char st = g_challenge.step;
    unsigned int f;

    switch (st) {
    case 0:
        g_challenge.b45 = 7;
        f = *(volatile unsigned int *)&g_challenge.flags;
        g_challenge.b46 = 4;
        g_challenge.w18 = 8;
        g_challenge.h3a = 30;
        g_challenge.flags = f | 0x400;
        g_challenge.flags |= 0x40;
        g_challenge.b44 = 0x8F;
        g_challenge.perSide[g_9e9720] = 22;
        g_challenge.step = g_challenge.step + 1;
        break;
    case 1:
        if (g_sceneId == 0x303) {
            g_challenge.step = st + 1;
        }
        break;
    case 2:
        if (g_1d4d918 & 0x40000) {
            g_challenge.h32 = 0x100;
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
