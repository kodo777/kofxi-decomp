#include "symbols.h"

extern int actor_needsTurnAround(char *p);

/* actor_turnAroundIfNeeded 0x18B5A0, 80 bytes */
/* desc: Turns the actor around when it needs to and returns whether it did. */
char actor_turnAroundIfNeeded(char *p)
{
    char r = actor_needsTurnAround(p);
    if (r) {
        actor_turnAround(p);
    }
    return r;
}
