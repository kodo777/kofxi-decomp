#include "symbols.h"

/* actor_clearBoxFlagBits12 0x193E90, 16 bytes */
/* desc: Clears bits 1 and 2 of the halfword flags at +0x90 of the actor's +0x314 block. */
void actor_clearBoxFlagBits12(unsigned short *p)
{
    p[72] &= 0xFFF9;
}
