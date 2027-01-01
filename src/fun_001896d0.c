#include "symbols.h"
#include "actor.h"

extern int actor_getMoveCancelCondition();

/* actor_checkMove10 0x1896D0, 128 bytes */
/* desc: Returns move 10 when the state, flags and timers allow it and the move is available. */
int actor_checkMove10(char *arg0)
{
    if (((Actor *)arg0)->state & 0xFE0) {
        return -1;
    }
    if (((Actor *)arg0)->flags490 & 0x2000) {
        return -1;
    }
    if (((Actor *)arg0)->t500) {
        return -1;
    }
    if (((Actor *)arg0)->timer) {
        return -1;
    }
    if (actor_getMoveCancelCondition(arg0, 10, 0) != 0) {
        return 10;
    }
    return -1;
}
