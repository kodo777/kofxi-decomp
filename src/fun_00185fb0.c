#include "symbols.h"

extern void actor_tickFlagHandlers(int *o);

/* actor_updateFlagHandlers 0x185FB0, 16 bytes */
/* desc: Wrapper for the per-frame routine that checks end conditions of active flag handlers and runs or clears them. */
void actor_updateFlagHandlers(int *o)
{
    actor_tickFlagHandlers(o);
}
