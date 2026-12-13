/* NON-MATCHING best attempt: best 73.7%: parked 2026-12-14 (3 checks): volatile casts on ALL accesses incl. the loads 478/468/488/060 and stores 470/460/480/060 -> byte-identical 73.7% (CW ignores volatile casts on non-volatile objects here; schedule unchanged); #pragma schedule off -> worse (lui/sw pairs in pure source order, both passes off). Rule analysis: target store order = statement order exactly (450,4b0,451,452,453,4a8,4a0,070,470,078,460,068,480,060) and each load follows the preceding store; ours sinks sw 470/460 below sw 078/068 (rule 3: height of the zero stores vs load chain? no - ours puts the zero stores first, i.e. the load->addiu->sw chain's stores lose a tie they win in target). The difference breaks the pre-colouring part: target's pre-pass keeps every zero-store lui adjacent to its store (all in v1 after colouring) but hoists lui 470/460 to just after sb 451 (rule 1 deadline or the register-class-full 'frees most registers' fallback), ours pre-pass hoists each zero-store lui one store ahead (v1/a0 alternation). Untried: scripts/ubprobe.py (stack residue, register-only part), opt_common_subs off, peephole off, a real struct for 0x1c0a450-0x1c0a4b0 / 0x1c0a060-078 (aliasing would serialize loads after stores as in target), permuter */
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
