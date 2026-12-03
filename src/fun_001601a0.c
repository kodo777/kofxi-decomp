#include "symbols.h"

/* actor_isAnimEnd 0x1601A0, 16 bytes */
/* desc: Tests the animation end bit used by the animation-end branch conditions. */
int actor_isAnimEnd(unsigned short *p)
{
    return (p[7] & 0x80) != 0;
}
