#include "symbols.h"

/* actor_clearColorEffect 0x1899A0, 16 bytes */
/* desc: Clears the actor's colour effect code and timer. */
void actor_clearColorEffect(Actor *p)
{
    p->colorEffectId = 0;
    p->colorEffectTimer = 0;
}
