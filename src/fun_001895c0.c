#include "symbols.h"
#include "actor.h"

extern int actor_getMoveCancelCondition();

/* actor_checkMove8 0x1895C0, 144 bytes */
/* desc: Returns move 8 when the state, flags and timers allow it and the move is available. */
int actor_checkMove8(void *arg0)
{
    unsigned int f = ((Actor *)arg0)->state;
    if (f & 0xfe0) {
        return -1;
    }
    if (f & 0x380000) {
        return -1;
    }
    if (((Actor *)arg0)->flags490 & 0x2000) {
        return -1;
    }
    if (((Actor *)arg0)->t500 != 0) {
        return -1;
    }
    if (((Actor *)arg0)->timer != 0) {
        return -1;
    }
    if (actor_getMoveCancelCondition(arg0, 8, 0) != 0) {
        return 8;
    } else {
        return -1;
    }
}
