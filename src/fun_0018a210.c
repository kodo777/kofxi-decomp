#include "symbols.h"

/* actor_getHealth 0x18A210, 64 bytes */
/* desc: Returns the side member's s08 value for the actor id, which the health checks use. */
short actor_getHealth(unsigned int a)
{
    return g_sides[(a & 0xc) >> 2].member[(a & 0x30) >> 4].s08;
}
