#include "symbols.h"
#include "actor.h"

/* actor_isAirJumpBlocked 0x188CE0, 128 bytes */
/* desc: Returns -1 when the air jump check is not allowed by the actor's capability bit, flags or state, otherwise 0. */
int actor_isAirJumpBlocked(char *p)
{
    int v;
    char c;
    if (!(((Actor *)p)->abilityFlags & 0x40)) return -1;
    if (((Actor *)p)->flags490 & 3) return -1;
    if (((Actor *)p)->flags494 & 0x08000400) return -1;
    v = ((Actor *)p)->state;
    if (v & 0x840) return -1;
    c = ((v & 0x780) != 0) ^ 1;
    return -c;
}
