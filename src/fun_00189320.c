#include "symbols.h"
#include "actor.h"

extern int actor_getMoveCancelCondition();

/* actor_checkMove0 0x189320, 128 bytes */
/* desc: Returns -1 unless the state allows move 0 and it is available, in which case it returns 0. */
int actor_checkMove0(char *arg0)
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
    return -(short)((actor_getMoveCancelCondition(arg0, 0, 0) != 0) ^ 1);
}
