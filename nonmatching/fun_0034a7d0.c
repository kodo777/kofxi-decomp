/* NON-MATCHING best attempt: best 96.2%: only differs in order of 'daddu s1,zero,zero' (off=0) vs 'daddu s2,zero,zero' (i=0): target does i=0 in beqz delay slot and off=0 after it. n is long (64-bit slt), (int)n used for index. Tried i/off init placement, for-init, if/do-while, n>=1. */
#include "symbols.h"

extern int FUN_003429b0(void *, void *);

/* FUN_0034a7d0 0x34A7D0, 208 bytes */
int FUN_0034a7d0(long n)
{
    int i;
    int off = 0;
    for (i = 0; i < n; i++) {
        if (FUN_003429b0(g_3d4098 + (int)n * 0x22 + 2, g_3d4098 + off + 2) == 0)
            return 0;
        off += 0x22;
    }
    return FUN_003429b0(s_9e9510, g_3d4098 + (int)n * 0x22 + 2) != 0;
}
