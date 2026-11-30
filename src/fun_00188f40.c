#include "symbols.h"

/* actor_needsWallJumpFlip 0x188F40, 80 bytes */
/* desc: Returns -1 when the actor's facing bit has to be toggled for a wall jump off the given screen edge. */
int actor_needsWallJumpFlip(unsigned char *p, short idx)
{
    if (idx == -1) {
        signed char r = ((p[0x8c] & 2) != 0) ^ 1;
        return -r;
    }
    return -((p[0x8c] & 2) != 0);
}
