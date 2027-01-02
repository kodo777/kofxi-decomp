#include "symbols.h"
#include "actor.h"

extern int actor_getMoveCancelCondition();

/* actor_checkMove4StateFlagGuard 0x189400, 128 bytes */
/* desc: Returns move 4 after also rejecting state bits 0x380000 and flags494 bit 0x200. */
int actor_checkMove4StateFlagGuard(char *arg0)
{
    int v = ((Actor *)arg0)->state;
    if (v & 0x380000) {
        return -1;
    }
    if (((Actor *)arg0)->flags494 & 0x200) {
        return -1;
    }
    if (v & 1) {
        return -1;
    }
    if (((Actor *)arg0)->timer) {
        return -1;
    }
    if (actor_getMoveCancelCondition(arg0, 4, 0) != 0) {
        return 4;
    }
    return -1;
}
