#include "symbols.h"

/* menu_findStreakRank 0x17C410, 176 bytes */
/* desc: Returns the position (0-9) the given 16-bit count (side field h14) would take in the second ranking table, or 10 if it
 * does not place. */
int menu_findStreakRank(unsigned short a)
{
    int i;
    switch (g_gameMode) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 13:
        return 10;
    }
    for (i = 0; i <= 9; i++) {
        RankRowShort *t = (g_gameMode == 6) ? &g_92ec50[i] : &g_92ecd0[i];
        if (t->value <= a)
            return i;
    }
    return 10;
}
