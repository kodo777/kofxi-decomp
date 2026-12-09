#include "symbols.h"

/* menu_resetRandomCharaPool 0x33DDA0, 240 bytes */
/* desc: Rebuilds the 48-entry random character pool, excluding locked characters. */
void menu_resetRandomCharaPool(void)
{
    int i;

    for (i = 0; i < 48; i++) {
        g_1dde830[i] = 0;
        if (i >= 33 && i < 40 && !(g_9bec80 & (1 << (i - 33)))) {
            g_1dde830[i] = 0xFF;
        }
        if (i >= 41 && i < 48 && !(g_9bec80 & (1 << (i - 34)))) {
            g_1dde830[i] = 0xFF;
        }
    }
    if (g_gameOpts.arcadeMode == 1) {
        g_1dde859 = 0xFF;
        g_1dde85a = 0xFF;
        g_1dde85b = 0xFF;
        g_1dde85c = 0xFF;
        g_1dde85d = 0xFF;
        g_1dde85e = 0xFF;
        g_1dde85f = 0xFF;
    }
    g_1dde858 = 0xFF;
}
