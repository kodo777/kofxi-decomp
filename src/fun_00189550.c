#include "symbols.h"
#include "actor.h"

extern int FUN_00164c60();

/* FUN_00189550 0x189550, 112 bytes */
int FUN_00189550(void *arg0)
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
    if (FUN_00164c60(arg0, 2, 0) != 0) {
        return 2;
    } else {
        return -1;
    }
}
