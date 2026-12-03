#include "symbols.h"
#include "challenge.h"
#include "scene.h"

extern short g_9bda62;
extern short g_9bda64;
extern int side_getPointActorByIndex(int);

/* challenge_judgeFoeSideFlag100 0x355ED0, 304 bytes */
/* desc: Challenge step handler with no time limit that waits for the opponent's side flag 0x100 and then for the opponent actor's
 * flag 1. */
int challenge_judgeFoeSideFlag100(void)
{
    int i;
    int r;
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        (*(int *)&g_challenge.flags) |= 0x40;
        (*(int *)&g_challenge.w18) = 7;
        g_challenge.h3a = -1;
        g_9bda64 = -1;
        g_9bda62 = -1;
        (*(int *)&g_challenge.w24) = 0;
        (*(unsigned char *)&g_challenge.step) += 1;
        break;
    case 1:
        i = g_9e9720 ^ 1;
        g_sides[i].i3c = 0xE0;
        if (g_sides[i].flags0c & 0x100) {
            (*(int *)&g_challenge.w10) |= 0x20;
            return 0;
        }
        r = side_getPointActorByIndex(i);
        if (((*(int *)&g_challenge.w10) & 0x20) && (*(unsigned int *)(r + 0x494) & 1)) {
            return 1;
        }
        break;
    }
    return 0;
}
