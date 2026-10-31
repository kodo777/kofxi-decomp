/* NON-MATCHING best attempt: 6 attempts, best 80.6%: 3-way short range compare (-1/0/-2); target has bnez->second compare with -1 as fallthrough 'b end', ours inverts the first branch (beqz) and places -1 differently. Tried early-return, nested if, ternary, result var, swapped compares. */
#include "symbols.h"

/* FUN_0018bc20 0x18BC20, 96 bytes */
int FUN_0018bc20(short *p)
{
    short v = *p;
    short hi = g_9bdb30 + 32;
    short lo = g_9bdb32 - 32;
    if (v > hi) {
        if (v >= lo)
            return -2;
        return 0;
    }
    return -1;
}
