#include "symbols.h"

extern int actor_getAttackParam(int, int, int);

/* actor_getAttackBaseStun 0x18C090, 144 bytes */
/* desc: Reads the attack's stun parameter for the given hit kind: field 6 by default, field 7 for kind 1 and 0 for kinds 2 and 3. */
short actor_getAttackBaseStun(int a, int b, int c)
{
    short r;

    switch (c) {
    case 0:
        r = actor_getAttackParam(a, b, 6);
        break;
    case 1:
        r = actor_getAttackParam(a, b, 7);
        break;
    case 2:
    case 3:
        r = 0;
        break;
    default:
        r = actor_getAttackParam(a, b, 6);
        break;
    }
    return r;
}
