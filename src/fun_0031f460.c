#include "symbols.h"

/* stage_setSideFlag 0x31F460, 32 bytes */
/* desc: Stores one side's flag byte, which stage_getCombinedSideFlags ORs together. */
int stage_setSideFlag(int idx, int val)
{
    g_1dc0378[idx] = val;
    return val;
}
