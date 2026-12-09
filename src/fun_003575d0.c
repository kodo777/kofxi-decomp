#include "symbols.h"
#include "challenge.h"

extern int side_judgeMatchWinner(void);

/* challenge_judgeWinUnlock0200 0x3575D0, 192 bytes */
/* desc: Challenge step handler that requires a win and grants unlock mask 0x200. */
int challenge_judgeWinUnlock0200(void)
{
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        g_challenge.b45 = 7;
        g_challenge.b46 = 7;
        g_challenge.b30 = 1;
        (*(int *)&g_challenge.w1c) = 3;
        (*(int *)&g_challenge.w20) = 3;
        (*(unsigned char *)&g_challenge.step) = (*(unsigned char *)&g_challenge.step) + 1;
        break;
    }
    if (g_1d4d918 & 0x80) {
        if (g_9e9720 == side_judgeMatchWinner()) {
            g_challenge.h32 = 0x200;
            return 1;
        }
        return 2;
    }
    if (g_1d4d918 & 0x40000) {
        return 2;
    }
    return 0;
}
