#include "symbols.h"
#include "challenge.h"
#include "scene.h"

/* challenge_judgeExtendComboBothMarks 0x357AE0, 736 bytes */
/* desc: Challenge step handler that, after both w10 marks 0x10000000 and 0x20000000 with 2 or more hits, requires the combo to
 * rise further. */
int challenge_judgeExtendComboBothMarks(void)
{
    unsigned char t;
    unsigned char s = g_challenge.step;

    switch (s) {
    case 0:
        g_challenge.w24 = 0;
        g_challenge.step = s + 1;
        break;
    case 1:
        g_sides[g_9e9720].i38 = 0x230;
        g_sides[g_9e9720].i3c = 0xe0;
        if (g_challenge.w10 & 0x10000000) {
            if (g_challenge.w10 & 0x20000000) {
                t = g_sides[g_9e9720].b07;
                if (t >= 2) {
                    g_challenge.w24 = t;
                    g_challenge.step = s + 1;
                }
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 2;
        if (g_sides[g_9e9720].h24 + g_sides[g_9e9720].h26 > 0) return 2;
        break;
    case 2:
        g_sides[g_9e9720].i38 = 0x230;
        g_sides[g_9e9720].i3c = 0xe0;
        t = g_sides[g_9e9720].b07;
        if ((int)g_challenge.w24 < (int)t) {
            g_challenge.step = s + 1;
            if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 1;
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 2;
        if (t == 0) g_challenge.step = 0;
        break;
    case 3:
        g_sides[g_9e9720].i38 = 0x230;
        g_sides[g_9e9720].i3c = 0xe0;
        if (g_sides[g_9e9720].b07 == 0) return 1;
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 1;
        break;
    }
    return 0;
}
