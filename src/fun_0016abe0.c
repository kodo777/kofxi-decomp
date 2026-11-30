#include "symbols.h"

extern void actor_runPostUpdate(char *p);

/* actor_postUpdateTask 0x16ABE0, 16 bytes */
/* desc: Task wrapper that runs actor_runPostUpdate on the actor stored in its work area. */
void actor_postUpdateTask(char *p)
{
    actor_runPostUpdate(*(char **)(p + 16));
}
