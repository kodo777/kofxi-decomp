/* NON-MATCHING best attempt: 82.5% best: stores in order 810,7c0,7d0,7c8,7e0 match except last two: ours pre-hoists lui a0/v1 (reuses a0) while target does lui v1/sw twice sequentially. Tried store permutations, chained assign, pointer type for 7c8, 7c0-first. */
#include "symbols.h"

/* FUN_00352210 0x352210, 48 bytes */
void FUN_00352210(void)
{
    g_1dde810 = 0;
    g_1dde7c0 = 1;
    g_1dde7d0 = 0;
    g_1dde7c8 = 0;
    g_1dde7e0 = 0;
}
