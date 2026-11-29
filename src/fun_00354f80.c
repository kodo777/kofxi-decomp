#include "symbols.h"
#include "challenge.h"


/* challenge_judgeEvent08x10 0x354F80, 304 bytes */
/* desc: Challenge step handler that clears after event bit 0x8 of w0c has fired 10 times and fails on KO or time over. */
int challenge_judgeEvent08x10(void)
{
    int s = g_challenge.step;
    switch (s) {
    case 0:
        g_challenge.b45 = 7;
        g_challenge.b46 = 4;
        g_challenge.b09 = 10;
        g_challenge.w24 = 0;
        g_challenge.step = s + 1;
        break;
    case 1: {
        g_sides[g_9e9720].i3c = 224;
        g_sides[g_9e9720].i38 = 560;
        if (g_challenge.w0c & 8) {
            g_challenge.w0c &= ~8;
            g_challenge.w24 = g_challenge.w24 + 1;
            if ((int)g_challenge.w24 >= 10) {
                return 1;
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 2;
        }
        break;
    }
    }
    return 0;
}
