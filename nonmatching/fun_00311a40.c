/* NON-MATCHING best attempt: best 69.6%: scheduler hoists g_1d50980/988 stores before the c8 load and call arg lui order differs (a1 first); target keeps &g_1d509c0 in a3 for final addu. Tried split globals, local base ptr (worse, s0 frame), zero-store order, temp pointer */
#include "symbols.h"

/* FUN_00311a40 0x311A40, 160 bytes */
void FUN_00311a40(void)
{
    char *base = (char *)g_1d509c0;
    FUN_001a3db0(s_403770, (int)base);
    g_1d4d940 = 0;
    g_1d4d938 = 0;
    g_1d4d930 = 0;
    g_1d4d928 = g_1d509c0[0];
    g_1d4d920 = g_1d509c4;
    g_1d50980 = g_1d509d0;
    g_1d50988 = g_1d50a10;
    g_1d50990 = (int *)(base + g_1d509c8);
}
