#include "symbols.h"
#include "challenge.h"

extern int side_judgeMatchWinner(void);

/* challenge_judgeWinHp0 0x356800, 192 bytes */
/* desc: Challenge step handler that sets the player's per-side value (apparently health) to 0 and requires a win. */
int challenge_judgeWinHp0(void)
{
    switch (g_challenge.step) {
    case 0:
        g_challenge.perSide[g_9e9720] = 0;
        g_challenge.step = g_challenge.step + 1;
        break;
    case 1:
        if (g_1d4d918 & 0x80) {
            if (g_9e9720 == side_judgeMatchWinner()) {
                return 1;
            }
            return 2;
        }
        if (g_1d4d918 & 0x40000) {
            return 2;
        }
        break;
    }
    return 0;
}
