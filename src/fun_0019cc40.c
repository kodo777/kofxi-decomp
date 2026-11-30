#include "symbols.h"
extern void array_setS16(short *arr, int idx, short val);

/* FUN_0019cc40 0x19CC40, 80 bytes */
void FUN_0019cc40(char *a0)
{
    pad_setSlotFlags((*(unsigned *)(a0 + 0xdc) & 0xc) >> 2, 8);
    array_setS16((short *)(a0 + 652), 0, 20);
}
