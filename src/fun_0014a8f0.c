#include "symbols.h"

/* actor_applyFlagRequests 0x14A8F0, 64 bytes */
/* desc: Applies the pending set bits and clear bits to a flag halfword and zeroes both requests. */
int actor_applyFlagRequests(unsigned short *p)
{
    p[0] = p[0] | p[1];
    p[1] = 0;
    p[0] = p[0] & (unsigned short)~p[2];
    p[2] = 0;
    return 0;
}
