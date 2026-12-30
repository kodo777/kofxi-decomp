#include "symbols.h"

/* menu_findScoreRank 0x17C330, 224 bytes */
/* desc: Returns the position (0-9) the given score would take in the current mode's ranking table, or 10 if it does not place. */
int menu_findScoreRank(unsigned arg)
{
    int i;
    RankRow *p4;
    int new_var;
    RankRow *p2, *p0, *t;

    switch (g_gameMode) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 13:
        return 10;
        return 10;
    default:
        i = 0;
        p4 = g_92edf0;
        p2 = g_92ed50;
        p0 = g_92ee90;
        for (; i <= (10 - 1); i++) {
            if (g_gameMode == 4) {
                if (1) {
                }
                t = p4;
            }
            else if (g_gameMode == 2)
                t = p2;
            else
                t = p0;
            new_var = t->score <= arg;
            if (new_var)
                return i;
            p4++;
            p2++;
            p0++;
        }
        return 10;
    }
}
