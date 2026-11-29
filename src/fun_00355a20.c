#include "symbols.h"
#include "challenge.h"

/* challenge_judgeEvent10000x10 0x355A20, 288 bytes */
/* desc: Challenge step handler that clears after event bit 0x10000 of w0c has fired 10 times, granting unlock mask 0x800. */
int challenge_judgeEvent10000x10(void)
{
    unsigned int f;
    unsigned char s = g_challenge.step;

    switch (s) {
    case 0:
        g_challenge.flags |= 0x1000;
        g_challenge.w18 = 8;
        g_challenge.flags |= 0x40;
        g_challenge.b44 = 0x8F;
        g_challenge.b09 = 10;
        g_challenge.step = s + 1;
        break;
    case 1:
        f = g_challenge.w0c;
        if (f & 0x10000) {
            g_challenge.w0c = f & 0xFFFEFFFF;
            g_challenge.w24 += 1;
            if ((int)g_challenge.w24 >= 10) {
                g_challenge.h32 = 0x800;
                g_challenge.step = 0xFF;
                return 1;
            }
        }
        f = g_1d4d918;
        if ((f & 0x80) || (f & 0x40000)) {
            return 2;
        }
        break;
    }
    return 0;
}
