#include "symbols.h"

extern int *side_getSlot1Task(unsigned int a);

/* side_getSlot1ActorById 0x189EC0, 48 bytes */
/* desc: Returns the actor work of the second current-member task for an actor id, or 0. */
int side_getSlot1ActorById(unsigned int a)
{
    int *p = side_getSlot1Task(a);
    if (p == 0) {
        return 0;
    }
    return p[4];
}
