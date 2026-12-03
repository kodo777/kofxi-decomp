#include "symbols.h"

/* actor_isAnimNewFrame 0x1601B0, 16 bytes */
/* desc: Tests the bit set when the animation has just decoded a new frame. */
int actor_isAnimNewFrame(unsigned int *p)
{
    return (p[2] & 0x20) != 0;
}
