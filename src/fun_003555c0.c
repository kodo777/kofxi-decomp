#include "symbols.h"
#include "challenge.h"

/* challenge_judgeSideFlag100x5 0x3555C0, 384 bytes */
/* desc: Challenge step handler that clears after the player's side flag 0x100 has been seen 5 times. */
int challenge_judgeSideFlag100x5(void)
{
    unsigned char st = g_challenge.step;
    int n;

    switch (st) {
    default:
        break;
    case 0:
        g_challenge.b09 = 5;
        g_challenge.w24 = 0;
        g_challenge.step = st + 1;
        break;
    case 1:
        g_sides[g_9e9720].i3c = 0xE0;
        g_sides[g_9e9720].i38 = 0x230;
        if (g_sides[g_9e9720].flags0c & 0x100) {
            g_challenge.w0c |= 0x20;
            n = g_challenge.w24 + 1;
            g_challenge.w24 = n;
            if (n >= 5) {
                g_challenge.step = st + 1;
                return 1;
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            g_challenge.step = g_challenge.step + 1;
            return 2;
        }
        if (g_sides[g_9e9720].h24 + g_sides[g_9e9720].h26 >= 2) {
            g_challenge.step = g_challenge.step + 1;
            return 2;
        }
        break;
    }
    return 0;
}
