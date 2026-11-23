/* NON-MATCHING best attempt: best 73.7%: pure reg-alloc/scheduling: target puts every zero-store address in v1 (lui v1;sb serialized) and hoists lui a2/a1 for 470/460 early; ours alternates v1/a0. Fixed saved attempt's +0x10 on __int128* (was +0x100) to +1, no % change. No effect: chained g_070=g_4a0=g_4a8=0, local volatile casts on 070/078/068. Try permuter or a struct/defined-in-unit layout */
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
    g_1c0a470 = g_1c0a478 + 1;
    g_1c0a078 = 0;
    g_1c0a460 = g_1c0a468 + 1;
    g_1c0a068 = 0;
    g_1c0a480 = g_1c0a488 + 1;
    g_1c0a060 |= 0x80;
}
