#include "symbols.h"

extern unsigned char actor_getOpponentSide(void);

/* side_getH12ByActor 0x18AE50, 80 bytes */
/* desc: Returns the h12 field of the side found through actor_getOpponentSide. */
unsigned short side_getH12ByActor(void)
{
    return g_sides[actor_getOpponentSide()].h12;
}
