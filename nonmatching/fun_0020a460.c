/* NON-MATCHING best attempt: best 73.7%: scheduler hoists lui/stores differently (target is near source-order, one lui per store); tried array vs separate byte globals, store reorder, volatile bytes/ints (worse) */
#include "symbols.h"

/* FUN_0020a460 0x20A460, 176 bytes */
void FUN_0020a460(void)
{
    g_1c0a450[0] = 0;
    g_1c0a4b0 = 0x80;
    g_1c0a451 = 0;
    g_1c0a452 = 0;
    g_1c0a453 = 0;
    g_1c0a4a8 = 0;
    g_1c0a4a0 = 0;
    g_1c0a070 = 0;
    g_1c0a470 = g_1c0a478 + 0x10;
    g_1c0a078 = 0;
    g_1c0a460 = g_1c0a468 + 0x10;
    g_1c0a068 = 0;
    g_1c0a480 = (void *)((char *)g_1c0a488 + 0x10);
    g_1c0a060 |= 0x80;
}
