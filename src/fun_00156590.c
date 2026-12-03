#include "symbols.h"

extern void actor_addToDrawQueue(int a);
extern void actor_runPostUpdate(int a);
extern void actor_queueCollision(int a);
extern void actor_updateColorEffect(int a);

/* fx_scriptUpdateActor 0x156590, 80 bytes */
/* desc: Effect script step that queues the actor for drawing and collision, runs post update and color effect, and keeps running. */
int fx_scriptUpdateActor(int unused, int arg)
{
    actor_addToDrawQueue(arg);
    actor_runPostUpdate(arg);
    actor_queueCollision(arg);
    actor_updateColorEffect(arg);
    return 0x80;
}
