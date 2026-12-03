#include "symbols.h"
#include "challenge.h"
#include "scene.h"

extern int side_getPointActorByIndex(int);

/* challenge_judgeEvent02x5 0x355D50, 384 bytes */
/* desc: Challenge step handler that clears after event bit 0x2 of w0c has fired 5 times with the player's gauges kept full. */
int challenge_judgeEvent02x5(void)
{
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        g_challenge.b09 = 5;
        (*(int *)&g_challenge.w24) = 0;
        (*(unsigned char *)&g_challenge.step) += 1;
        break;
    case 1:
        g_sides[g_9e9720].i38 = 560;
        g_sides[g_9e9720].i3c = 224;
        side_getPointActorByIndex(g_9e9720);
        if (g_challenge.w0c & 2) {
            g_challenge.w0c &= ~2;
            if (++(*(int *)&g_challenge.w24) >= 5) {
                return 1;
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 2;
        }
        if (g_sides[g_9e9720].h24 + g_sides[g_9e9720].h26 >= 2) {
            return 2;
        }
        break;
    }
    return 0;
}
