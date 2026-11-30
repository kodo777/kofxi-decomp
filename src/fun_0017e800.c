#include "symbols.h"

extern void actor_addToDrawQueue(void);

/* actor_queueDraw 0x17E800, 16 bytes */
/* desc: Passes the actor to actor_addToDrawQueue, which appends it to a per-frame list; it is skipped on blink frames. */
void actor_queueDraw(void)
{
    actor_addToDrawQueue();
}
