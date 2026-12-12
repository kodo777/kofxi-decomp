#include "symbols.h"

extern unsigned char actor_getOpponentSide(void);

/* side_setH12ByActor 0x18AEA0, 80 bytes */
/* desc: Stores the h12 field of the side found through actor_getOpponentSide. */
int side_setH12ByActor(int unused, unsigned short arg)
{
    g_sides[actor_getOpponentSide()].h12 = arg;
    return 0;
}
