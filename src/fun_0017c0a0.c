#include "symbols.h"

extern unsigned char  g_9bb818;
extern unsigned short g_9bda88;
extern unsigned char  g_9bdaa0;
extern unsigned char  g_9bb6d0[];  /* stride 80, byte at +0x24 */
extern unsigned short g_9bb6b0[];
extern unsigned short g_9bb6b8[];
extern unsigned char  g_9bb6a8[];
extern unsigned short g_9bb6c0[];
extern unsigned char  g_gameMode;

/* scene_NameEntryInit 0x17C0A0, 528 bytes */
/* desc: Flags each side whose result qualifies for a ranking table and resets its name entry input state. */
void scene_NameEntryInit(void)
{
    int i;
    int j;

    g_9bb818 = 0;
    g_9bda88 = g_9bda88 & 3;
    for (i = 0; i < g_9bdaa0; i++) {
        for (j = 0; j < 2; j++) {
            if ((g_9bdb00 & (1 << i)) && (g_9bda88 & (1 << j))) {
                if (g_gameMode == GM_ENDLESS) {
                    if (menu_findStreakRank(g_sides[i].h14) < 10) {
                        g_9bda58[i] |= 2;
                        g_9bb6d0[i * 80 + 0x24] = 0;
                        g_9bb6b0[i] = 0;
                        g_9bb6b8[i] = 0;
                        g_9bb6a8[i] = 0;
                        g_9bb6c0[i] = 0;
                    }
                } else if (j == 0) {
                    if (menu_findScoreRank(g_sides[i].i44) < 10) {
                        g_9bda58[i] |= 1;
                        g_9bb6d0[i * 80 + 0x24] = 0;
                        g_9bb6b0[i] = 0;
                        g_9bb6b8[i] = 0;
                        g_9bb6a8[i] = 0;
                        g_9bb6c0[i] = 0;
                    }
                } else {
                    if (menu_findStreakRank(g_sides[i].h14) < 10) {
                        g_9bda58[i] |= 2;
                        g_9bb6d0[i * 80 + 0x24] = 0;
                        g_9bb6b0[i] = 0;
                        g_9bb6b8[i] = 0;
                        g_9bb6a8[i] = 0;
                        g_9bb6c0[i] = 0;
                    }
                }
            }
        }
    }
}
