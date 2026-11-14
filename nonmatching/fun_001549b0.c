/* NON-MATCHING best attempt: best 70.4%: volatile scalar stores give right instruction set but scheduler hoists li 1 / lui and register assignment differ; struct members 68%, plain scalars merge loads (49.9%) */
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
    V(g_settings.flags) |= SETF_0;
    V(g_settings.b0d) = 1;
    V(g_settings.flags) |= SETF_1;
    V(g_settings.flags) |= SETF_2;
    V(g_settings.flags) |= SETF_3;
    V(g_settings.flags) |= SETF_5;
    V(g_settings.flags) |= SETF_4;
}
