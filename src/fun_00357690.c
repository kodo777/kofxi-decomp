#include "symbols.h"
#include "challenge.h"
/* desc: Challenge step handler with h3a = 2 and player per-side value 0 that clears on time over, with the opponent's gauges kept
 * full. */
int challenge_judgeSurvive2Hp0(void) {
    int i;
    switch (g_challenge.step) {
    case 0:
        g_challenge.flags |= 0x100000;
        g_challenge.w18 = 9;
        g_challenge.h3a = 2;
        g_challenge.b44 = 0xF;
        g_challenge.perSide[g_9e9720] = 0;
        g_challenge.step++;
        break;
    case 1:
        i = g_9e9720 ^ 1;
        g_sides[i].i38 = 0x230;
        g_sides[i].i3c = 0xE0;
        if (g_1d4d918 & 0x40000) return 1;
        if (g_1d4d918 & 0x80) return 2;
        break;
    }
    return 0;
}
