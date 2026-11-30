#include "symbols.h"

extern unsigned char actor_getSide(void);

/* side_getOpponentTeamId 0x18A0E0, 80 bytes */
/* desc: Returns the team id byte of the opposing side. */
unsigned char side_getOpponentTeamId(void)
{
    return g_sides[actor_getSide()].b04;
}
