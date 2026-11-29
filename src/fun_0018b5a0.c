#include "symbols.h"

extern int actor_needsTurnAround(char *p);

/* FUN_0018b5a0 0x18B5A0, 80 bytes */
char FUN_0018b5a0(char *p)
{
    char r = actor_needsTurnAround(p);
    if (r) {
        actor_turnAround(p);
    }
    return r;
}
