#include "symbols.h"
#include "challenge.h"

/* challenge_judgeSurvive30Unlock0100 0x3552C0, 304 bytes */
/* desc: Challenge step handler with h3a = 30 that clears on time over, fails on KO and grants unlock mask 0x100. */
int challenge_judgeSurvive30Unlock0100(void)
{
    unsigned char st = g_challenge.step;

    switch (st) {
    case 0:
        g_challenge.b45 = 7;
        g_challenge.b46 = 4;
        g_challenge.flags |= 0x400;
        g_challenge.flags |= 0x40;
        g_challenge.w18 = 8;
        g_challenge.h3a = 30;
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
