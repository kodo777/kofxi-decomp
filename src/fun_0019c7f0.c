#include "symbols.h"

extern void array_setS16(short *arr, int idx, short val);

/* actor_setFlags49cMask78Set28CTo40 0x19C7F0, 48 bytes */
/* desc: ORs 0x78 into the actor word at 0x49C and sets element 0 of the halfword array at 0x28C to 40. */
void actor_setFlags49cMask78Set28CTo40(char *a0)
{
    *(int *)(a0 + 1180) |= 0x78;
    array_setS16((short *)(a0 + 652), 0, 40);
}

void func_0019C810(void)
{
}
