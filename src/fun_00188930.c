#include "symbols.h"
#include "actor.h"
#include "challenge.h"

/* actor_isJumpStartBlocked 0x188930, 208 bytes */
/* desc: Returns -1 when flags, state or challenge rules forbid the jump start, otherwise 0. */
int actor_isJumpStartBlocked(char *p)
{
    unsigned int f;
    if (((Actor *)p)->flags490 & 3) return -1;
    if (((Actor *)p)->flags494 & 0x08000400) return -1;
    f = ((Actor *)p)->state;
    if (f & 0x840) return -1;
    if (g_gameMode == 7) {
        if (g_challenge.b0b) return -1;
        if ((((((Actor *)p)->id) & 0xC) >> 2) == g_9e9720 && (g_challenge.flags & 0x40000000)) return -1;
    }
    return -(char)(((f & 0x20) != 0) ^ 1);
}
