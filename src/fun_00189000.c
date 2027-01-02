#include "symbols.h"
#include "actor.h"

extern int actor_getMoveCancelCondition();
extern int actor_needsTurnAround();
extern int actor_isTurnMoveBlocked(char *p);

/* actor_checkTurnMove 0x189000, 160 bytes */
/* desc: Returns turn-around move 37 or 38 (chosen by state bit 8) when the actor needs to turn and the move is available. */
int actor_checkTurnMove(char *arg0)
{
    if ((char)actor_isTurnMoveBlocked(arg0) < 0) {
        return -1;
    }
    if (actor_needsTurnAround(arg0) == 0) {
        return -1;
    }
    if (((Actor *)arg0)->state & 8) {
        return actor_getMoveCancelCondition(arg0, 0x26, 0) ? 0x26 : -1;
    }
    return actor_getMoveCancelCondition(arg0, 0x25, 0) ? 0x25 : -1;
}
