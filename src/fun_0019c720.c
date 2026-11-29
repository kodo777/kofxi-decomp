#include "symbols.h"

extern void aft_requestStop(int a);

/* FUN_0019c720 0x19C720, 80 bytes */
void FUN_0019c720(char *o)
{
    o[247] = 0;
    *(unsigned *)(o + 1176) |= 0x40;
    aft_requestStop(*(int *)(o + 220));
    *(unsigned *)(o + 1176) &= ~0x200;
}
