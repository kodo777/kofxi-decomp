#include "symbols.h"
#include "actor.h"

extern int FUN_00164c60();

/* FUN_00189480 0x189480, 112 bytes */
int FUN_00189480(void *arg0)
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
