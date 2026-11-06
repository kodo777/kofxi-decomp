#include "symbols.h"
#include "actor.h"

extern int FUN_00164c60();

/* FUN_001896d0 0x1896D0, 128 bytes */
int FUN_001896d0(char *arg0)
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
    if (FUN_00164c60(arg0, 10, 0) != 0) {
        return 10;
    }
    return -1;
}
