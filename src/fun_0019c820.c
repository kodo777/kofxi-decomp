#include "symbols.h"

/* FUN_0019c820 0x19C820, 32 bytes */
void FUN_0019c820(char *a, unsigned short i)
{
    short *p = (short *)(a + 0x100) + i * 4;
    p[0] = 0x203;
    p[2] = 0x258;
}
