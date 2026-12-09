#include "symbols.h"
#include "challenge.h"

extern int side_judgeMatchWinner(void);

/* challenge_judgeWinUnlock0040 0x354ED0, 176 bytes */
/* desc: Challenge step handler that keeps the player's gauges full and, on a win, sets clear-reward unlock mask 0x40. */
int challenge_judgeWinUnlock0040(void)
{
    unsigned char i = g_9e9720;
    g_sides[i].i3c = 224;
    g_sides[i].i38 = 560;
    if (g_1d4d918 & 0x80) {
        if (i == side_judgeMatchWinner()) {
            g_challenge.h32 = 0x40;
            return 1;
        }
        return 2;
    }
    if (g_1d4d918 & 0x40000) {
        return 2;
    }
    return 0;
}
