/* NON-MATCHING best attempt: best 73.7%: pure reg-alloc/scheduling: target puts every zero-store address in v1 (lui v1;sb serialized) and hoists lui a2/a1 for 470/460 early; ours alternates v1/a0. Parked tier 2026-11-26: object byte-identical (73.7%) with #pragma opt_propagation off and with local volatile casts on ALL ten zero/const stores (450-453,4b0,4a8,4a0,070,078,068): the store/lui schedule ignores volatility and this pragma. Earlier no effect: chained g_070=g_4a0=g_4a8=0, volatile on 070/078/068. Untried: opt_common_subs off, schedule/peephole pragmas, a struct for 0x1c0a450-0x1c0a4b0 (one symbol), statement reorder of pointer assignments; permuter */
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
