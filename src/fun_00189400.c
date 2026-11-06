#include "symbols.h"
#include "actor.h"

extern int FUN_00164c60();

/* FUN_00189400 0x189400, 128 bytes */
int FUN_00189400(char *arg0)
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
    if (FUN_00164c60(arg0, 4, 0) != 0) {
        return 4;
    }
    return -1;
}
