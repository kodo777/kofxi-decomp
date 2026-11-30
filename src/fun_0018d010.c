#include "symbols.h"

extern int side_countRemainingMembers(int);
extern int versus_clampedDiff(unsigned char);

/* side_clampStockGauge 0x18D010, 976 bytes */
/* desc: Clamps one of a side's two stock gauges to its limits, or forces it to maximum under practice, option or handicap
 * settings. */
void side_clampStockGauge(int arg0, int arg1, int arg2)
{
    short n = 3 - side_countRemainingMembers(arg2);
    if (n <= 0) n = 0;
    switch (arg0) {
    case 0:
        if (g_gameMode == 8 && g_practice.o6 >= 2) {
            g_sides[arg2 & 0xFF].i38 = 560;
        } else if (g_gameMode == 13 && versus_clampedDiff(arg2) < -5) {
            g_sides[arg2 & 0xFF].i38 = 560;
        } else if (!(g_9e9478 & 0xFF000000) && g_gameMode != 8 && g_gameMode != 6 && g_gameMode != 7
                   && (g_sceneId & 0xFF00) != 0x100 && ((unsigned char *)&g_gameOpts.o7)[arg2 & 0xFF] == 1) {
            g_sides[arg2 & 0xFF].i38 = 560;
        }
        if (g_sides[arg2 & 0xFF].i38 >= n * 112 + 336) g_sides[arg2 & 0xFF].i38 = n * 112 + 336;
        if (g_sides[arg2 & 0xFF].i38 >= 560) g_sides[arg2 & 0xFF].i38 = 560;
        if (g_sides[arg2 & 0xFF].i38 <= 0) g_sides[arg2 & 0xFF].i38 = 0;
        break;
    case 1:
        if (g_gameMode == 8 && g_practice.o6 > 0) {
            g_sides[arg2 & 0xFF].i3c = 224;
        } else if (g_gameMode == 13 && versus_clampedDiff(arg2) < -5) {
            g_sides[arg2 & 0xFF].i3c = 224;
        } else if (!(g_9e9478 & 0xFF000000) && g_gameMode != 8 && g_gameMode != 6 && g_gameMode != 7
                   && (g_sceneId & 0xFF00) != 0x100 && ((unsigned char *)&g_gameOpts.o9)[arg2 & 0xFF] == 1) {
            g_sides[arg2 & 0xFF].i3c = 224;
        }
        if (g_sides[arg2 & 0xFF].i3c >= 224) g_sides[arg2 & 0xFF].i3c = 224;
        if (g_sides[arg2 & 0xFF].i3c <= 0) g_sides[arg2 & 0xFF].i3c = 0;
        break;
    }
}
