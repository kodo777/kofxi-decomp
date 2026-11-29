#include "symbols.h"

extern unsigned short g_9bda88;
extern unsigned char g_9bdb10;

/* FUN_0019ec00 0x19EC00, 192 bytes */
void FUN_0019ec00(void)
{
    int i;
    int r;

    g_9bda88 = g_9bda88 & 0xFFFE;
    for (i = 0; i < 4; i++) {
        if (g_9bdb10 & (1 << i)) {
            r = menu_findScoreRank(g_sides[i].i44);
            if (r < 10) {
                g_9bda88 = g_9bda88 | 1;
                g_9bb828[i] = r;
                g_4155d8 = r + 1;
            }
        }
    }
}
