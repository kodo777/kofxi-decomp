#include "symbols.h"
void FUN_0013b290(void);

extern unsigned char g_415bf0;

/* side_resetTeamRandom 0x13B420, 64 bytes */
/* desc: restarts the random character bag and calls side_resetTeamWithChara with the next draw */
void side_resetTeamRandom(int a)
{
    g_415bf0 = 0;
    FUN_0013b290();
    side_resetTeamWithChara(a, menu_drawRandomChara());
}
