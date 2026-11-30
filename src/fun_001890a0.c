#include "symbols.h"
#include "actor.h"

/* desc: Returns -1 when the actor's state or flags forbid a turn-around move. */
int actor_isTurnMoveBlocked(int *p) {
    if (((Actor *)p)->state & 0x1F787FE1) {
        return -1;
    }
    if (((Actor *)p)->flags490 & 3) {
        return -1;
    }
    return -((((Actor *)p)->flags494 & 0x08000400) != 0);
}
