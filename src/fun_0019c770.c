#include "symbols.h"

/* FUN_0019c770 0x19C770, 32 bytes */
void FUN_0019c770(char *a, unsigned short i)
{
    short *p = (short *)(a + 0x100) + i * 4;
    p[0] = 0x203;
    p[2] = 0x12c;
}
