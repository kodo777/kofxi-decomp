#include "symbols.h"

extern RankRowShort g_35e560[];   /* default rows of g_92ecd0 */
extern RankRowShort g_35e5e0[];   /* default rows of g_92ec50 */

/* result_initStreakRankings 0x150570, 560 bytes */
/* desc: Fills the two streak ranking tables from the default data. */
void result_initStreakRankings(void)
{
    int i = 0;
    RankRowShort *a = g_35e560;
    RankRowShort *b = g_92ecd0;
    RankRowShort *c = g_35e5e0;
    RankRowShort *d = g_92ec50;
    for (; i < 10; i += 5) {
        b[0] = a[0]; d[0] = c[0];
        b[1] = a[1]; d[1] = c[1];
        b[2] = a[2]; d[2] = c[2];
        b[3] = a[3]; d[3] = c[3];
        b[4] = a[4]; d[4] = c[4];
        a += 5; b += 5; c += 5; d += 5;
    }
}
