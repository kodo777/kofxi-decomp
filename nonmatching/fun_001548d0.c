/* NON-MATCHING best attempt: no gain beyond 95.6%: moving zero stores before loop with reordered static stores reaches 86.5% (zeros before FF but li/move schedule differs); pragma/volatile/forced-unroll/if(i==0) and manual-unroll variants worse; GAP_ENV_PAD scan 0..2400 stable at 930. */
/* NON-MATCHING best attempt: best 95.6%: f0/e0/350 must sit in the unrolled FF-loop block ahead of the FF stores. Session 2026-12-15: opt_loop_invariants off + f0/e0/350 at top of loop body 95.6 (kept in the body, but dead-store elimination keeps only the last iteration's copy -> lands before 828[3]); invariants off + stores before loop 78.8; separate 4-trip loop for f0/e0/350 before FF loop 78.8 (merged into block 1); 86.5 swapped single-block variant + invariants off 86.5 (li 0xff and a0/a1 moves still scheduled after f0/e0); opt_unroll_loops on + if(i==0){3 stores} 42.8 (not unrolled). Untried: anything that keeps only the FIRST iteration's copy (peeling), opt_dead_assignments off with body stores */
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
*/
