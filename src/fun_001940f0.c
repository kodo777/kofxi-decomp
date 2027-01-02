#include "symbols.h"
extern void actor_runCatchChecks(void);

/* actor_runCollisionPass 0x1940F0, 48 bytes */
/* desc: Runs the three collision stages: catch checks, queued hit checks and the actor-versus-actor pass. */
void actor_runCollisionPass(void)
{
    actor_runCatchChecks();
    actor_runQueuedHitChecks();
    actor_runPushChecks();
}
