#include "symbols.h"

/* actor_clearGuardCancelRequests 0x1699A0, 32 bytes */
/* desc: Clears the low five request bits of the actor word at 0x4A0 that the guard cancel check consumes. */
void actor_clearGuardCancelRequests(Actor *p)
{
    p->guardCancelFlags &= ~0x1F;
}
