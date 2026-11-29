#include "symbols.h"

extern int actor_getAttackParam(int, int, int);

/* FUN_0018c060 0x18C060, 48 bytes */
short FUN_0018c060(int a, int b)
{
    return (short)actor_getAttackParam(a, b, 9);
}
