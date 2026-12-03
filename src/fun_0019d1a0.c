#include "symbols.h"

extern unsigned char g_9bdb10;
extern signed char g_9bd9f8;
int side_getBattleWinnerType(void);

/* FUN_0019d1a0 0x19D1A0, 176 bytes */
void FUN_0019d1a0(void)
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
