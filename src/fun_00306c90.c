#include "symbols.h"
extern void FUN_00301ae0(int, int);
extern void pause_setPage(void *a);

/* pause_returnToMenuPage 0x306C90, 192 bytes */
/* desc: Goes back from a sub page to the top pause menu page that matches the game mode. */
void pause_returnToMenuPage(void)
{
    FUN_00301ae0(0, 9);
    g_1dde818 = 0;
    switch (g_gameMode) {
    case 14:
        pause_setPage((void *)FUN_00305a00);
        break;
    case 1:
    case 3:
    case 5:
        pause_setPage((void *)pause_versusMenuPage);
        break;
    case 7:
        pause_setPage((void *)pause_challengeMenuPage);
        break;
    default:
        pause_setPage((void *)pause_defaultMenuPage);
        break;
    }
}
