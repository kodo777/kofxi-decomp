#include "symbols.h"
#include "actor.h"

/* actor_turnAround 0x18B580, 32 bytes */
/* desc: Flips the actor's facing bit and clears state bit 0. */
void actor_turnAround(char *p)
{
    ((Actor *)p)->flipFlags ^= 2;
    ((Actor *)p)->state &= ~1;
}
