#include "symbols.h"

extern int actor_getAttackParam(int, int, int);

/* FUN_0018c090 0x18C090, 144 bytes */
short FUN_0018c090(int a, int b, int c)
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
