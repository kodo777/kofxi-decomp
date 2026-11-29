#include "symbols.h"
#include "challenge.h"

/* challenge_judgeEvent01x5 0x354D30, 240 bytes */
/* desc: Challenge step handler that clears after event bit 0x1 of w0c has fired 5 times and fails on KO or time over. */
int challenge_judgeEvent01x5(void)
{
    unsigned char s = g_challenge.step;
    switch (s) {
    case 0:
        g_challenge.w18 = 3;
        g_challenge.flags |= 0x40;
        g_challenge.flags |= 0x80000;
        g_challenge.b09 = 5;
        g_challenge.w24 = 0;
        g_challenge.step = s + 1;
    default:
        break;
    case 1:
        if (g_challenge.w0c & 1) {
            g_challenge.w0c &= ~1;
            g_challenge.w24 = g_challenge.w24 + 1;
            if ((int)g_challenge.w24 >= 5) {
                return 1;
            }
        }
        break;
    }
    if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
        return 2;
    }
    return 0;
}
