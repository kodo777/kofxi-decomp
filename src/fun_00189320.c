#include "symbols.h"
#include "actor.h"

extern int FUN_00164c60();

/* FUN_00189320 0x189320, 128 bytes */
int FUN_00189320(char *arg0)
{
    int v = ((Actor *)arg0)->state;
    if (v & 0x1FE0) {
        return -1;
    }
    if (v & 0x380001) {
        return -1;
    }
    if (v & 0x04000000) {
        return -1;
    }
    return -(short)((FUN_00164c60(arg0, 0, 0) != 0) ^ 1);
}
