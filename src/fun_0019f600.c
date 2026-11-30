#include "symbols.h"
extern long FUN_001215e8(long a, int b);
extern long FUN_001a6a40(void);

/* fun_0019f600 0x19F600, 96 bytes */
/* desc: Reads the hardware timer and converts it to a scaled microsecond count. */
int sys_getTimeMicros(void)
{
    int r = (int)FUN_001215e8(FUN_001a6a40() * 1000000, 0x08CA0000);
    return (unsigned int)(r * 100) >> 7;
}
