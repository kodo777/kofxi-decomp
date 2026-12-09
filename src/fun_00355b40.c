#include "symbols.h"
#include "challenge.h"

extern short g_9bda62;
extern short g_9bda64;
extern int side_judgeMatchWinner(void);

/* challenge_judgeWinByTimeOver 0x355B40, 256 bytes */
/* desc: Challenge step handler that clears only when the player is the winner at time over and fails on KO. */
int challenge_judgeWinByTimeOver(void)
{
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        g_challenge.b45 = 6;
        g_challenge.b46 = 5;
        (*(unsigned char *)&g_challenge.step) = (*(unsigned char *)&g_challenge.step) + 1;
        break;
    case 1:
        g_9bda60 = 99;
        g_9bda64 = 90;
        g_9bda62 = 90;
        (*(unsigned char *)&g_challenge.step) = (*(unsigned char *)&g_challenge.step) + 1;
        break;
    case 2:
        (*(int *)&g_challenge.flags) |= 0x8000;
        if (g_1d4d918 & 0x40000) {
            if (g_9e9720 == side_judgeMatchWinner()) {
                return 1;
            }
            return 2;
        }
        if (g_1d4d918 & 0x80) {
            return 2;
        }
        break;
    }
    return 0;
}
