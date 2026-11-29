#include "symbols.h"

extern unsigned char actor_getSide(void);

/* side_getH12ByActor 0x18AE50, 80 bytes */
/* desc: Returns the h12 field of the side found through actor_getSide. */
unsigned short side_getH12ByActor(void)
{
    return g_sides[actor_getSide()].h12;
}
