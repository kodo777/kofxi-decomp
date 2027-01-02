#include "symbols.h"
#include "actor.h"

extern int actor_getMoveCancelCondition();

/* actor_checkMove2 0x189550, 112 bytes */
/* desc: Returns move 2 when the state, flags and timer allow it and the move is available. */
int actor_checkMove2(void *arg0)
{
    if (((Actor *)arg0)->state & 0x380000) {
        return -1;
    }
    if (((Actor *)arg0)->flags494 & 0x200) {
        return -1;
    }
    if (((Actor *)arg0)->timer != 0) {
        return -1;
    }
    if (actor_getMoveCancelCondition(arg0, 2, 0) != 0) {
        return 2;
    } else {
        return -1;
    }
}
