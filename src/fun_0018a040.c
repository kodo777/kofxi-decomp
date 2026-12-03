#include "symbols.h"

extern int *side_getPointTaskByIndex(void);

/* side_getPointActorByIndex 0x18A040, 48 bytes */
/* desc: Returns the actor work of the point member task for the side with the given index, or 0. */
int side_getPointActorByIndex(void)
{
    int *p = side_getPointTaskByIndex();
    return p ? p[4] : 0;
}
