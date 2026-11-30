#include "symbols.h"
#include "actor.h"

extern int FUN_00164c60();

/* actor_checkMove4 0x1893a0, 96 bytes */
/* desc: Returns move 4 when state bit 1 and the timer are clear and the move is available. */
int actor_checkMove4(void *arg0)
{
    if (((Actor *)arg0)->state & 1) {
        return -1;
    }
    if (((Actor *)arg0)->timer != 0) {
        return -1;
    }
    if (FUN_00164c60(arg0, 4, 0) != 0) {
        return 4;
    } else {
        return -1;
    }
}
