#include "symbols.h"
#include "actor.h"

extern int actor_getMoveCancelCondition();

/* actor_checkMove1 0x1894f0, 96 bytes */
/* desc: Returns move 1 when state bits 0x380000 and the timer are clear and the move is available. */
int actor_checkMove1(void *arg0)
{
    if (((Actor *)arg0)->state & 0x380000) {
        return -1;
    }
    if (((Actor *)arg0)->timer != 0) {
        return -1;
    }
    if (actor_getMoveCancelCondition(arg0, 1, 0) != 0) {
        return 1;
    } else {
        return -1;
    }
}
