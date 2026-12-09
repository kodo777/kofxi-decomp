#include "symbols.h"
extern void array_setS16(short *arr, int idx, short val);
/* desc: Clears bit 0x80000 of the actor word at 0x49C and sets element 0 of the halfword array at 0x28C to 31. */
void actor_clearFlag49cBit80000Set28CTo31(char *p)
{
    *(int *)(p + 0x49c) &= 0xFFF7FFFF;
    array_setS16((short *)(p + 652), 0, 31);
}

void func_0019C7C0(void)
{
}
