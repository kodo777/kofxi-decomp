#include "symbols.h"

extern unsigned short g_9bd160;
extern int actor_getAttackParam(unsigned short, unsigned char, int);

/* actor_getCheckAttackParam0 0x1970A0, 48 bytes */
/* desc: returns attack parameter 0 of the given attack for the character currently set up as the checking attacker */
unsigned char actor_getCheckAttackParam0(int a)
{
    return actor_getAttackParam(g_9bd160, a, 0);
}
