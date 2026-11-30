#include "symbols.h"

/* sys_getTimeDiff 0x19F5F0, 16 bytes */
/* desc: Returns the difference between a start time and an end time. */
int sys_getTimeDiff(int a, int b)
{
    return b - a;
}
