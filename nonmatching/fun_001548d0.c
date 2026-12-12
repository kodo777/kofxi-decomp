/* NON-MATCHING best attempt: best 95.6% (saved loop-before shape). Session 2026-12-12 vs b198 scheduler rule: target = [9 zero stores in source order, unswapped][li 0xff][f0,e0,92f350 + a0/a1 moves][8 FF stores][calls]. The loop-before shape reproduces block 1 (li hoisted to the loop preheader = LICM, so a block boundary after da08) but puts f0/e0/350 after the FF stores by tie/source order (rule: ties keep statement order). Any source with f0/e0/350 before the loop puts them in the first block (invariant stores in the loop body get hoisted to the preheader too), and that block comes out pair-swapped with li sunk below f0/e0 (rule 4 class sinking): i=0 before the stores + for(;i<4;) 78.8, if(i==0){3 stores} in body (loop not unrolled) worse, empty for loop / label before f0 78.8 (merged away), 3 stores unconditionally in body 78.8 (hoisted), volatile f0/e0/350 + loop after 83.7. Broken part of the rule: f0/e0/350 must sit in the unrolled-loop block ahead of the FF stores, i.e. after the preheader but before the body in schedule order; no source tried puts them there. Untried: a body whose f0/e0/350 stores depend on i so they are not hoisted but fold away after unrolling, a second (non-hoistable) loop or inline holding f0/e0/350, opt_loop_invariants off */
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
*/
