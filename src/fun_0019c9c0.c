#include "symbols.h"

extern void array_setS16(short *arr, int idx, short val);

/* actor_setArray28CEntry0To22 0x19C9C0, 32 bytes */
/* desc: Sets element 0 of the actor's halfword array at 0x28C to 22. */
void actor_setArray28CEntry0To22(char *a0)
{
    array_setS16((short *)(a0 + 652), 0, 22);
}

void func_0019C9D0(void)
{
}
