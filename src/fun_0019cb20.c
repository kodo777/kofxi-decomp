#include "symbols.h"
extern void array_setS16(short *arr, int idx, short val);

/* FUN_0019cb20 0x19CB20, 80 bytes */
void FUN_0019cb20(char *a0)
{
    pad_setSlotFlags((*(unsigned *)(a0 + 0xdc) & 0xc) >> 2, 4);
    array_setS16((short *)(a0 + 652), 0, 18);
}
