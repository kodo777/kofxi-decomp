#include "symbols.h"

extern int *side_getSlot1Task(void);

/* side_getSlot1ActorById 0x189EC0, 48 bytes */
/* desc: Returns the actor work of the second current-member task for an actor id, or 0. */
int side_getSlot1ActorById(void)
{
    int *p = side_getSlot1Task();
    if (p == 0) {
        return 0;
    }
    return p[4];
}
