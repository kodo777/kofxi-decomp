#include "symbols.h"
#include "actor.h"

extern int FUN_00164c60();

/* actor_checkMove4FlagGuard 0x189480, 112 bytes */
/* desc: Returns move 4 after also rejecting flags494 bit 0x200. */
int actor_checkMove4FlagGuard(void *arg0)
{
    if (((Actor *)arg0)->flags494 & 0x200) {
        return -1;
    }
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
