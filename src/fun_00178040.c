#include "symbols.h"

/* FUN_00178040 0x178040, 80 bytes */
int FUN_00178040(unsigned int a)
{
    int g = g_9bda28;
    int r = sys_getTimeMicros();
    return -((unsigned int)sys_getTimeDiff(g, r) >= a);
}
