#include "symbols.h"
#include "challenge.h"
#include "scene.h"

extern int side_getPointActorByIndex(int);

/* challenge_judgeSideFlag04x5 0x355C40, 272 bytes */
/* desc: Challenge step handler that clears after the player's side flag 0x4 has been seen 5 times. */
int challenge_judgeSideFlag04x5(void)
{
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        g_challenge.b09 = 5;
        (*(int *)&g_challenge.w24) = 0;
        (*(unsigned char *)&g_challenge.step) += 1;
        break;
    case 1:
        (*(int *)&g_challenge.w18) = 8;
        side_getPointActorByIndex(g_9e9720 ^ 1);
        if (*(unsigned int *)((char *)&g_sides[0].flags0c + g_9e9720 * 0x248) & 4) {
            if (++(*(int *)&g_challenge.w24) >= 5) {
                return 1;
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 2;
        }
        break;
    }
    return 0;
}
