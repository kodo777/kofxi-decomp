#include "symbols.h"
#include "challenge.h"

extern int side_judgeMatchWinner(void);

/* challenge_judgeWinUnlock0020 0x354E20, 176 bytes */
/* desc: Challenge step handler that keeps the player's gauges full and, on a win, sets clear-reward unlock mask 0x20. */
int challenge_judgeWinUnlock0020(void)
{
    unsigned char i = g_9e9720;
    *(int *)((char *)&g_sides[0].i3c + i * 0x248) = 0xE0;
    *(int *)((char *)&g_sides[0].i38 + i * 0x248) = 0x230;
    if (g_1d4d918 & 0x80) {
        if (i == side_judgeMatchWinner()) {
            (*(short *)&g_challenge.h32) = 0x20;
            return 1;
        }
        return 2;
    }
    if (g_1d4d918 & 0x40000) {
        return 2;
    }
    return 0;
}
