#include "symbols.h"

/* actor_setColorEffect 0x1899B0, 16 bytes */
/* desc: Sets the actor's colour effect code and its duration. */
void actor_setColorEffect(Actor *p, short a, short b)
{
    p->colorEffectId = a;
    p->colorEffectTimer = b;
}
