#include "symbols.h"

/* result_isTimeBudgetSpent 0x178040, 80 bytes */
/* desc: Returns nonzero once the time elapsed since the stored timestamp reaches the given budget. */
int result_isTimeBudgetSpent(unsigned int a)
{
    int g = g_9bda28;
    int r = sys_getTimeMicros();
    return -((unsigned int)sys_getTimeDiff(g, r) >= a);
}
