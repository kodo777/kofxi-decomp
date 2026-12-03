#include "symbols.h"

extern int actor_getAttackParam(int, int, int);

/* actor_getAttackParam9 0x18C060, 48 bytes */
/* desc: Returns field 9 of the attack parameter record for the given arguments, sign-extended to 16 bits. */
short actor_getAttackParam9(int a, int b)
{
    return (short)actor_getAttackParam(a, b, 9);
}
