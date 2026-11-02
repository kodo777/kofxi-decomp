#include "symbols.h"

extern long FUN_001a6a40(void);
extern long FUN_001215e8(long a, int b);

/* fun_0019f600 0x19F600, 96 bytes */
int FUN_0019f600(void)
{
    int r = (int)FUN_001215e8(FUN_001a6a40() * 1000000, 0x08CA0000);
    return (unsigned int)(r * 100) >> 7;
}
