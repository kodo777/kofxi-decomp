#include "symbols.h"

extern void FUN_00162030(int a);

/* FUN_0019c720 0x19C720, 80 bytes */
void FUN_0019c720(char *o)
{
    o[247] = 0;
    *(unsigned *)(o + 1176) |= 0x40;
    FUN_00162030(*(int *)(o + 220));
    *(unsigned *)(o + 1176) &= ~0x200;
}
