#include "symbols.h"

extern void array_setS16(short *arr, int idx, short val);

/* actor_setArray28CEntry0To23 0x19D030, 32 bytes */
/* desc: Sets element 0 of the actor's halfword array at 0x28C to 23. */
void actor_setArray28CEntry0To23(char *a0)
{
    array_setS16((short *)(a0 + 652), 0, 23);
}

void func_0019D040(void)
{
}
