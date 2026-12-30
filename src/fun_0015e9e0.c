#include "symbols.h"
void scene_WinQuoteCalcSideBonus(int);

extern unsigned char g_9bda50;

/* scene_WinQuoteCalcBonus 0x15E9E0, 192 bytes */
/* desc: Runs the per-side result score calculation for the side picked by g_9bda50, or for every side whose b0a is 2, at the start
 * of the win quote load task. */
void scene_WinQuoteCalcBonus(void)
{
    int i;

    switch (g_9bda50) {
    case 0:
        scene_WinQuoteCalcSideBonus(0);
        break;
    case 1:
        scene_WinQuoteCalcSideBonus(1);
        break;
    case 2:
    case 3:
    default:
        for (i = 0; i < 4; i++) {
            if (g_sides[i].b0a == 2) {
                scene_WinQuoteCalcSideBonus(i);
            }
        }
        break;
    }
}
