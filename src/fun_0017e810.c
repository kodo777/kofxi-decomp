#include "symbols.h"

extern void actor_runPostUpdate(int a);
extern void actor_tickFlagHandlers(int a);
extern void actor_queueCollision(int a);
extern void actor_updateColorEffect(int a);

/* actor_finishFrameUpdate 0x17E810, 64 bytes */
/* desc: Runs the end-of-frame actor steps: post update, flag handler tick, collision queueing and colour effect. */
void actor_finishFrameUpdate(int a)
{
    actor_runPostUpdate(a);
    actor_tickFlagHandlers(a);
    actor_queueCollision(a);
    actor_updateColorEffect(a);
}
