#include "symbols.h"
extern void FUN_00194560(void);

/* actor_runCollisionPass 0x1940F0, 48 bytes */
/* desc: Runs the three collision stages: catch checks, queued hit checks and the actor-versus-actor pass. */
void actor_runCollisionPass(void)
{
    FUN_00194560();
    actor_runQueuedHitChecks();
    actor_runPushChecks();
}
