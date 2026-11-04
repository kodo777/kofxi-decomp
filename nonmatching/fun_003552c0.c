/* NON-MATCHING best attempt: best 75.5%: switch on g_1dfbed2 with local st (case1 uses st+1) matches structure; target hoists lw g_1dfbee4 early and keeps unfolded ori 0x400/ori 0x40 (we fold to 0x440 and schedule differently). Tried local flags, |= twice, volatile ee4 (worse), if-chain (wrong layout). */
#include "symbols.h"

/* FUN_003552c0 0x3552C0, 304 bytes */
int FUN_003552c0(void)
{
    unsigned char st = g_1dfbed2;
    unsigned int flags;

    switch (st) {
    case 0:
        flags = g_1dfbee4 | 0x400;
        g_1dfbf15 = 7;
        g_1dfbf16 = 4;
        g_1dfbee8 = 8;
        g_1dfbf0a = 30;
        g_1dfbee4 |= 0x400;
        g_1dfbee4 |= 0x40;
        g_1dfbf14 = 0x8F;
        g_1dfbf0c[g_9e9720] = 22;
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
