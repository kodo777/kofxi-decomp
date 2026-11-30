#include "symbols.h"

/* actor_clearColorEffect 0x1899A0, 16 bytes */
/* desc: Clears the actor's colour effect code and timer. */
void actor_clearColorEffect(Actor *p)
{
    p->h4f8 = 0;
    p->s4f6 = 0;
}
