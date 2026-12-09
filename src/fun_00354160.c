#include "symbols.h"

extern int side_judgeMatchWinner(void);

/* fun_00354160 0x354160, 112 bytes */
/* desc: Returns 1 for a player win, 2 for a loss or flag 0x40000, and 0 while undecided. */
int challenge_checkMatchResult(void)
{
    if (g_1d4d918 & 0x80) {
        if (g_9e9720 == side_judgeMatchWinner()) {
            return 1;
        }
        return 2;
    }
    if (g_1d4d918 & 0x40000) {
        return 2;
    }
    return 0;
}
