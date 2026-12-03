#include "symbols.h"

/* actor_setBytes2B9To33 0x19CD10, 32 bytes */
/* desc: Sets the actor bytes at 0x2B9, 0x2E1 and 0x309 (stride 0x28) to 0x33. */
void actor_setBytes2B9To33(char *a)
{
    a[0x2B9] = 0x33;
    a[0x2E1] = 0x33;
    a[0x309] = 0x33;
}
