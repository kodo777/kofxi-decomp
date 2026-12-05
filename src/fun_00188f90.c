#include "symbols.h"
#include "actor.h"

/* actor_isWallJumpBlocked 0x188F90, 112 bytes */
/* desc: Returns -1 when state, flags or the missing capability bit 0x80 forbid a wall jump. */
int actor_isWallJumpBlocked(char *p)
{
    if (((Actor *)p)->state & 0x840) return -1;
    if (((Actor *)p)->flags490 & 3) return -1;
    if (((Actor *)p)->flags494 & 0x08000400) return -1;
    return -(char)(((((Actor *)p)->abilityFlags & 0x80) != 0) ^ 1);
}
