#include "symbols.h"

/* actor_clearBoxFlagBit0 0x193E80, 16 bytes */
/* desc: Clears bit 0 of the halfword flags at +0x90 of the actor's +0x314 block. */
void actor_clearBoxFlagBit0(unsigned short *p)
{
    p[72] &= 0xFFFE;
}
