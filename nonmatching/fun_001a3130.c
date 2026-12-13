/* NON-MATCHING best attempt: best 63.8%: scheduling-only; breaks rule 3 (height) after colouring: ours picks lui v1 (chain lui-addiu-addu-sh, height 4) over ready addiu a0 (height 3), target keeps addiu a0 first as if the two tied (source order) or lui v1 were not yet ready. Phase 2026-12-11 tried: plain int off (63.8), volatile on all three stores to chain sh order and equalise heights (identical 63.8), chained assignment dc=e4=d2=0 (identical 63.8). Earlier: opt_propagation off, opt_common_subs off (worse), pointer locals, store permutations, unsigned off, struct-array form (worse), inline a*0xA0, halfword index. Needs permuter or a source where the 3rd base is computed later (e.g. separate block/inline helper). */
#include "symbols.h"

/* FUN_001a3130 0x1A3130, 80 bytes */
void FUN_001a3130(unsigned char a)
{
    int off = a * 0xA0;
    *(unsigned short *)((char *)&g_9be8d2 + off) = 0;
    *(unsigned short *)((char *)&g_9be8e4 + off) = 0;
    *(unsigned short *)((char *)&g_9be8dc + off) = 0;
}
