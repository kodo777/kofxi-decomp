#include "symbols.h"

/* time_ticksToMs 0x19F5D0, 32 bytes */
/* desc: Converts a tick count to milliseconds by multiplying by 100 and shifting right by 7. */
unsigned int time_ticksToMs(int a)
{
    return (unsigned int)(a * 100) >> 7;
}
