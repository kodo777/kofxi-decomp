#include "symbols.h"

/* actor_tickHitCheckTimer 0x193F30, 64 bytes */
/* desc: Counts down the actor timer at 0x39A, used by the attack box check, unless blocking state flags are set. */
void actor_tickHitCheckTimer(Actor *p)
{
    char *b = ((char *)p) + 0x314;
    char *a = ((char *)p) + 0x268;
    short n = p->hitCheckTimer;
    if (n != 0 && !(*(int *)(a + 8) & 0xDB600)) {
        *(short *)(b + 0x86) = n - 1;
    }
}
