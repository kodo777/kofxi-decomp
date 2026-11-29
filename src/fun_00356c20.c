#include "symbols.h"
#include "challenge.h"


/* challenge_judgeSideFlag08Then10 0x356C20, 496 bytes */
/* desc: Challenge step handler that requires the player's side flag 0x8 followed by side flag 0x10. */
int challenge_judgeSideFlag08Then10(void)
{
    unsigned char s = g_challenge.step;
    switch (s) {
    case 0:
        g_challenge.step = s + 1;
        break;
    case 1: {
        unsigned a;
        g_sides[g_9e9720].i38 = 0x230;
        g_sides[g_9e9720].i3c = 0xE0;
        a = g_sides[g_9e9720].flags0c;
        if ((a & 8) && !(g_challenge.w10 & 0x4000)) {
            g_challenge.w10 |= 0x2000;
        }
        if ((a & 0x10) && (g_challenge.w10 & 0x2000)) {
            g_challenge.w0c |= 0x4000;
            g_challenge.step = g_challenge.step + 1;
            if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
                return 1;
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 2;
        }
        break;
    }
    case 2: {
        g_sides[g_9e9720].i38 = 0x230;
        g_sides[g_9e9720].i3c = 0xE0;
        if (g_challenge.w10 == 0) {
            return 1;
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 1;
        }
        break;
    }
    }
    return 0;
}
