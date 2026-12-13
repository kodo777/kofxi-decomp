#include "symbols.h"

extern int actor_getOpponentSide(unsigned int a);

/* side_setH12ByActor 0x18AEA0, 80 bytes */
/* desc: Stores the h12 field of the side found through actor_getOpponentSide. */
int side_setH12ByActor(unsigned int a, unsigned short arg)
{
    g_sides[(unsigned char)actor_getOpponentSide(a)].h12 = arg;
    return 0;
}
