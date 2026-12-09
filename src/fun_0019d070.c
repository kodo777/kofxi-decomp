#include "symbols.h"

extern void array_setS16(short *arr, int idx, short val);

/* actor_setArray28CEntry0To32 0x19D070, 32 bytes */
/* desc: Sets element 0 of the actor's halfword array at 0x28C to 32. */
void actor_setArray28CEntry0To32(char *a0)
{
    array_setS16((short *)(a0 + 652), 0, 32);
}

void func_0019D080(void)
{
}
