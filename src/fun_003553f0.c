#include "symbols.h"
#include "challenge.h"
#include "scene.h"

extern int side_getPointActorByIndex(int);

/* challenge_judgeSideFlag80x5 0x3553F0, 464 bytes */
/* desc: Challenge step handler that clears after the player's side flag 0x80 has been seen 5 times. */
int challenge_judgeSideFlag80x5(void)
{
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        g_challenge.b09 = 5;
        (*(int *)&g_challenge.w24) = 0;
        (*(unsigned char *)&g_challenge.step) += 1;
        break;
    case 1:
        g_sides[g_9e9720].i3c = 224;
        g_sides[g_9e9720].i38 = 560;
        if (!side_getPointActorByIndex(g_9e9720)) {
            return 0;
        }
        if (g_sides[g_9e9720].flags0c & 0x80) {
            g_challenge.w0c |= 0x10;
            if (++(*(int *)&g_challenge.w24) >= 5) {
                (*(unsigned char *)&g_challenge.step) += 1;
                return 1;
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            (*(unsigned char *)&g_challenge.step) += 1;
            return 2;
        }
        if (g_sides[g_9e9720].h24 + g_sides[g_9e9720].h26 >= 2) {
            (*(unsigned char *)&g_challenge.step) += 1;
            return 2;
        }
        break;
    }
    return 0;
}
