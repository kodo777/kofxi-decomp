#include "symbols.h"

extern int actor_getOpponentSide(unsigned int a);

/* side_getH12ByActor 0x18AE50, 80 bytes */
/* desc: Returns the h12 field of the side found through actor_getOpponentSide. */
unsigned short side_getH12ByActor(unsigned int a)
{
    return g_sides[(unsigned char)actor_getOpponentSide(a)].h12;
}
