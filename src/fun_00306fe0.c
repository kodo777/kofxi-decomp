#include "symbols.h"

/* menu_setCursorFromGameMode 0x306FE0, 96 bytes */
extern signed char g_mainMenuModes[2][6];

/* desc: Finds the game mode in a 2x6 table and stores its row and column as the menu cursor. */
void menu_setCursorFromGameMode(void)
{
    int i, j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 6; j++) {
            if (g_gameMode == g_mainMenuModes[i][j]) {
                g_1dde800 = j;
                g_1dde7f8 = i;
                return;
            }
        }
    }
}
