/* NON-MATCHING best attempt: best 95.6%: f0/e0/350 must open the second block (after li v1,255 and before 828[0]); no gain. Session 2026-12-22, explain only: f0/e0/350 merge into block 1 (12 differing words) with a 1-trip or 2-trip loop {f0/e0/350 + 8 literal FF stores} (1-trip also with invariants on); indexed FF loop + f0/e0/350 + literal FF stores (dead loop vanishes with its block boundary); 2-trip (&g_9bd9f0)[i*-16]=0 loop + 350 + literal FF stores; 4-trip {f0/e0/350,828[i],820[i]} invariants off + literal FF stores or a second FF loop. 2-trip outer {f0/e0/350, inner 4-trip FF loop} invariants off: outer stays rolled (59 words) but block 1 is right. Untried: opt_dead_assignments off with body stores; all 11 stores literal in a 4-trip loop */
#include "symbols.h"

extern unsigned int g_9ba1f8;
extern unsigned char g_9bd9f8;
extern unsigned char g_9bd9e8;
extern unsigned char g_9bd9d8;
extern unsigned char g_9bda08;
extern unsigned char g_9bd9f0;
extern unsigned char g_9bd9e0;
extern unsigned short g_92f350;
extern unsigned short g_9bdab0_dummy;

/* FUN_001548d0 0x1548D0, 224 bytes */
void FUN_001548d0(void)
{
    int i;

    g_9ba1f8 = 0;
    g_9bdaa0 = 2;
    g_9bdb10 = 0;
    g_9bd9f8 = 0;
    g_9bdb00 = 0;
    g_9bd9e8 = 0;
    g_sceneId = 0;
    g_9bd9d8 = 0;
    g_9bda08 = 0;
    for (i = 0; i < 4; i++) {
        g_9bb828[i] = 0xFF;
        g_9bb820[i] = 0xFF;
    }
    g_9bd9f0 = 0;
    g_9bd9e0 = 0;
    g_92f350 = 0;
    scene_setRankingPages(0, 0);
    side_applyContinueLimit();
    side_resetAll();
}

/* 86.5% variant (loop after, pairs written swapped; only the li 0xff hoist differs):
    g_9ba1f8 = 0; g_9bdb10 = 0; g_9bdaa0 = 2; g_9bdb00 = 0; g_9bd9f8 = 0;
    g_sceneId = 0; g_9bd9e8 = 0; g_9bda08 = 0; g_9bd9d8 = 0;
    g_9bd9e0 = 0; g_9bd9f0 = 0; g_92f350 = 0;
    for (i = 0; i < 4; i++) { g_9bb828[i] = 0xFF; g_9bb820[i] = 0xFF; }
   Session 2026-12-15 (all opt_loop_invariants off unless noted):
    f0/e0/350 before loop 78.8; f0/e0/350 at top of the loop body 95.6 (not hoisted, but dead-store
    elimination keeps only the LAST iteration's copy, so they land before 828[3]/820[3]);
    separate 4-trip loop holding f0/e0/350 then FF loop 78.8 (merged into block 1);
    86.5 variant + invariants off 86.5 (li/a0/a1 still after f0/e0); opt_unroll_loops on +
    if (i == 0) {3 stores} in body 42.8 (still not unrolled).
   Session 2026-12-22 (explain only, 12 differing words each unless noted; f0/e0/350 merge into block 1):
    1-trip loop holding f0/e0/350 + 8 literal FF stores, invariants on or off; the same with 2 trips;
    indexed FF loop, then f0/e0/350, then literal FF stores (the loop dies, so does its block boundary);
    2-trip (&g_9bd9f0)[i * -16] = 0 loop, then 350 and literal FF stores;
    4-trip loop {f0/e0/350, 828[i], 820[i]} (invariants off), then literal FF stores or a second FF loop.
    2-trip outer loop {f0/e0/350, inner 4-trip FF loop}: outer stays rolled, 59 words, but block 1 is right.
*/
