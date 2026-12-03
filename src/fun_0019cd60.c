#include "symbols.h"

/* actor_setFlags49cMask3C00000 0x19CD60, 48 bytes */
extern void array_setS16(short *arr, int idx, short val);

/* desc: ORs 0x03C00000 into the actor word at 0x49C and sets element 0 of the array at 0x28C to 41. */
void actor_setFlags49cMask3C00000(char *p)
{
    *(int *)(p + 1180) |= 0x03C00000;
    array_setS16((short *)(p + 652), 0, 41);
}

void func_0019CD80(void)
{
}
