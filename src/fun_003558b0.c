#include "symbols.h"
#include "challenge.h"

/* challenge_judgeSideFlag10 0x3558B0, 368 bytes */
/* desc: Challenge step handler whose objective is the player's side flag 0x10 occurring once. */
int challenge_judgeSideFlag10(void)
{
    unsigned char s = g_challenge.step;
    switch (s) {
    case 0:
        g_challenge.step = s + 1;
        break;
    case 1:
        g_sides[g_9e9720].i3c = 0xE0;
        g_sides[g_9e9720].i38 = 0x230;
        if (g_sides[g_9e9720].flags0c & 0x10) {
            g_challenge.w0c |= 0x4000;
            g_challenge.step = s + 1;
            if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 1;
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 2;
        break;
    case 2:
        if (g_challenge.w0c == 0) return 1;
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 1;
        break;
    default:
        break;
    }
    return 0;
}
