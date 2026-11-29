#include "symbols.h"

/* actor_needsTurnAround 0x18B570, 16 bytes */
/* desc: Returns bit 0 of flags498, which gates the turn states and the facing flip. */
int actor_needsTurnAround(Actor *p)
{
    return (p->flags498 & 1) != 0;
}
