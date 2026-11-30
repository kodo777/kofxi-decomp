#include "symbols.h"

extern void side_registerScoreRank(int);
extern void side_registerStreakRank(int);
extern void side_setEntryGameOver(int);

/* side_dropOut 0x19EB30, 208 bytes */
/* desc: removes a side from play, registers its rankings, starts its entry countdown and sets its countdown flag */
void side_dropOut(int side)
{
    int s = side & 0xFF;
    int bit;
    g_sides[s].b0a = 0;
    bit = 1 << s;
    g_9bdb10 &= ~bit;
    g_9bdb00 |= bit;
    side_registerScoreRank(side);
    side_registerStreakRank(side);
    g_9bda78 = 0;
    g_9bda7a = 59;
    side_setEntryGameOver(side);
    g_9bdaf0 |= bit << 2;
}
