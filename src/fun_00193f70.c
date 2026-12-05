#include "symbols.h"

/* actor_tickCatchCheckTimer 0x193F70, 64 bytes */
/* desc: Counts down the actor timer at 0x39C, used by the catch box check, unless blocking state flags are set. */
void actor_tickCatchCheckTimer(Actor *p)
{
    char *b = ((char *)p) + 0x314;
    char *a = ((char *)p) + 0x268;
    short n = p->catchCheckTimer;
    if (n != 0 && !(*(int *)(a + 8) & 0xDB600)) {
        *(short *)(b + 0x88) = n - 1;
    }
}
