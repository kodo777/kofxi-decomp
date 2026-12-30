#include "symbols.h"

extern unsigned char g_9bdb10;
extern signed char g_9bd9f8;
int side_getBattleWinnerType(void);

/* scene_advanceBattleIndex 0x19D1A0, 176 bytes */
/* desc: Advances the battle counter that selects the next stage and opponent team, unless side_getBattleWinnerType returns
 * nonzero. */
void scene_advanceBattleIndex(void)
{
    unsigned char i;
    unsigned char j;

    if ((unsigned char)side_getBattleWinnerType() != 0) {
        return;
    }
    g_9bd9f8 = g_9bd9f8 + 1;
    for (i = 0; i < 4; i++) {
        if (g_9bdb10 & (1 << i)) break;
    }
    for (j = 0; j < 4; j++) {
        if (!(g_9bdb10 & 0xff & (1 << j))) break;
    }
}
