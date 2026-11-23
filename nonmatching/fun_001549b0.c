/* NON-MATCHING best attempt: best 70.5%: volatile only on flags (others plain) gives the same 70.5%, so volatility of the non-flag stores is irrelevant; flags written as x equals x or k: same; b0d store after the SETF_1 or: 69.2%. Target hoists li t5,1 and the 6 flag luis into t4..a0 and loads flags for the SETF_1 or before the b0d store; ours puts the flag luis in a7..a4 and stores b0d first. Next: a different flags access form (bitfield, pointer) or the permuter */
#include "symbols.h"

extern void FUN_00336d50(void);

#define V(x) (*(volatile unsigned char *)&(x))

/* FUN_001549b0 0x1549B0, 256 bytes */
void FUN_001549b0(void)
{
    FUN_00336d50();
    V(g_settings.b07) = 0;
    V(g_settings.optB) = g_gameOpts.o2;
    V(g_settings.b08) = 0;
    V(g_settings.optA) = g_gameOpts.o1;
    V(g_settings.b06) = 0;
    V(g_settings.b09) = 127;
    V(g_settings.b0a) = 3;
    V(g_settings.b0b) = 3;
    V(g_settings.flags) = 0;
    V(g_settings.flags) = V(g_settings.flags) | SETF_0;
    V(g_settings.b0d) = 1;
    V(g_settings.flags) = V(g_settings.flags) | SETF_1;
    V(g_settings.flags) = V(g_settings.flags) | SETF_2;
    V(g_settings.flags) = V(g_settings.flags) | SETF_3;
    V(g_settings.flags) = V(g_settings.flags) | SETF_5;
    V(g_settings.flags) = V(g_settings.flags) | SETF_4;
}
