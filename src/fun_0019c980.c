#include "symbols.h"

extern void array_setS16(short *arr, int idx, short val);

/* actor_setArray28CEntry0To21 0x19C980, 32 bytes */
/* desc: Sets element 0 of the actor's halfword array at 0x28C to 21. */
void actor_setArray28CEntry0To21(char *a0)
{
    array_setS16((short *)(a0 + 652), 0, 21);
}

void func_0019C990(void)
{
}
