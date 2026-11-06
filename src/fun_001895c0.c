#include "symbols.h"
#include "actor.h"

extern int FUN_00164c60();

/* FUN_001895c0 0x1895C0, 144 bytes */
int FUN_001895c0(void *arg0)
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
    if (FUN_00164c60(arg0, 8, 0) != 0) {
        return 8;
    } else {
        return -1;
    }
}
