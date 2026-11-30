#include "symbols.h"
#include "challenge.h"

extern short actor_checkLinkSwap(int a, int b);

/* actor_updateLinkSwaps 0x197BE0, 272 bytes */
/* desc: clears the swapped flags, then swaps the link data of every member that passes the swap check */
void actor_updateLinkSwaps(void)
{
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            int *p = g_sides[i].memberPtr[j];
            if (p != 0) {
                *((unsigned char *)((int *)p[4]) + 0x3A6) = 0;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (actor_checkLinkSwap(i, j) == 0) {
                actor_swapLinkRoles(i, j);
                if (g_gameMode == 7 && (g_challenge.flags & 0x08000000)) {
                    g_challenge.w0c |= 0x08000000;
                }
            }
        }
    }
}
