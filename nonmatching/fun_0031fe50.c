/* NON-MATCHING best attempt: 79.4%: after 'if(g<=0) g=0' CW keeps g in a0 and emits dsll32/dsra32 sign-extend of 0 plus reuse instead of reloading with lh; tried short/ushort+casts, g<1, struct member, hoisting m. Untried: different clamp macro shape, volatile */
#include "symbols.h"

/* FUN_0031fe50 0x31FE50, 80 bytes */
void FUN_0031fe50(void)
{
    int m;
    if (g_9bdb22.v <= 0) {
        g_9bdb22.v = 0;
    }
    m = g_92f102 - 480;
    if (g_9bdb22.v >= m) {
        g_9bdb22.v = m;
    }
}
