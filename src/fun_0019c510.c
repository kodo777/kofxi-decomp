#include "symbols.h"

/* FUN_0019c510 0x19C510, 16 bytes */
extern void array_setS16(short *arr, int idx, short val);

void FUN_0019c510(char *p)
{
    array_setS16((short *)(p + 652), 0, 17);
}
