#include "symbols.h"

/* time_msToTicks 0x19F660, 32 bytes */
/* desc: Inverse of the tick-to-ms conversion: shifts left by 7 and divides by 100. */
unsigned int time_msToTicks(unsigned int a)
{
    return (a << 7) / 100;
}
