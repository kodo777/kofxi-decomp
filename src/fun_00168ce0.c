#include "symbols.h"
#include "actor.h"

/* actor_getHorizontalMoveIndex 0x168CE0, 80 bytes */
/* desc: Returns 0, 1 or 2 for neutral, positive or negative horizontal movement from the actor's state flags or velocity. */
int actor_getHorizontalMoveIndex(char *arg0)
{
    int flags = ((Actor *)arg0)->state;
    int r;
    if (flags & 0x20000000) {
        r = 1;
    } else if (flags & 0x40000000) {
        r = 2;
    } else {
        int v = ((Actor *)arg0)->velX;
        if (v < 0) {
            r = 2;
        } else {
            r = v > 0;
        }
    }
    return r;
}
