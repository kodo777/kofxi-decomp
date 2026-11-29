#include "symbols.h"
#include "actor.h"

extern int FUN_00164c60();
extern int actor_needsTurnAround();
extern int FUN_001890a0();

/* FUN_00189000 0x189000, 160 bytes */
int FUN_00189000(char *arg0)
{
    if ((char)FUN_001890a0() < 0) {
        return -1;
    }
    if (actor_needsTurnAround(arg0) == 0) {
        return -1;
    }
    if (((Actor *)arg0)->state & 8) {
        return FUN_00164c60(arg0, 0x26, 0) ? 0x26 : -1;
    }
    return FUN_00164c60(arg0, 0x25, 0) ? 0x25 : -1;
}
