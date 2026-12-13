#include "symbols.h"

extern int actor_getOpponentSide(unsigned int a);

/* side_getOpponentTeamId 0x18A0E0, 80 bytes */
/* desc: Returns the team id byte of the opposing side. */
unsigned char side_getOpponentTeamId(unsigned int a)
{
    return g_sides[(unsigned char)actor_getOpponentSide(a)].b04;
}
