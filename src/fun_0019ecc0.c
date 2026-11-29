#include "symbols.h"

extern unsigned short g_9bda88;

/* side_checkStreakRankings 0x19ECC0, 224 bytes */
/* desc: in game modes 0 and 6 records the streak-ranking position of each active side and sets the streak bit of g_9bda88 if any
 * placed in the top ten */
void side_checkStreakRankings(void)
{
    int i;
    int v;

    g_9bda88 = g_9bda88 & 0xFFFD;
    if (g_gameMode == 0 || g_gameMode == 6) {
        for (i = 0; i < 4; i++) {
            if (g_9bdb10 & (1 << i)) {
                v = menu_findStreakRank(g_sides[i].h14);
                if (v < 10) {
                    g_9bda88 = g_9bda88 | 2;
                    g_4155d0 = v + 1;
                    g_9bb820[i] = v;
                }
            }
        }
    }
}
