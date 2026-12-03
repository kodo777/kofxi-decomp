#include "symbols.h"

/* actor_setArray28CEntry0To17 0x19C510, 16 bytes */
extern void array_setS16(short *arr, int idx, short val);

/* desc: Sets element 0 of the actor's halfword array at 0x28C to 17. */
void actor_setArray28CEntry0To17(char *p)
{
    array_setS16((short *)(p + 652), 0, 17);
}
