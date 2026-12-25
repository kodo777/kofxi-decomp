/* NON-MATCHING best attempt: best 98.1%: unchanged (loop form; li 255 is hoisted to the loop preheader, so d9d8 is single-lui, but dad0/d9d0 stay after the unrolled 0xFF stores by statement order). Tried 2026-12-25 (6 attempts): dad0/d9d0 before the loop (86.0%: they pair with d9d8 on v1/v0 because li 255 then lands after them), unrolled i=0xFF before d9d8 (86.0%), unrolled + #pragma opt_propagation off (69.8%: whole function reorders), zero stores inside the loop under if (i == 0) (52.7%: loop no longer unrolled), chained g_9bd9d0 = g_9bdad0 = 0 after the loop (98.1%). Need: li 255 before d9d8 AND dad0/d9d0 before the 0xFF stores. Next: FF stores through a pointer that may alias dad0/d9d0 (forces their order) with the loop kept before them, opt_common_subs off / no_branch_likely on the loop form, permuter on the loop form */
#include "symbols.h"

extern int g_9ba1f8;
extern signed char g_9bd9f8;
extern signed char g_9bd9f0;
extern signed char g_9bd9e0;
extern signed char g_9bda08;
extern short g_92f350;
extern int g_9bda10;
extern signed char g_9bdac8;
extern signed char g_9bd9e8;
extern signed char g_9bd9d8;
extern signed char g_9bdad0;
void scene_setRankingPages(unsigned char a, unsigned char b);
void side_applyContinueLimit(void);
void side_resetAll(void);

/* FUN_00154700 0x154700, 256 bytes */
void FUN_00154700(void)
{
    int i;

    g_9ba1f8 = 0;
    g_9bdb10 = 0;
    g_9bdaa0 = 2;
    g_9bdb00 = 0;
    g_9bd9f8 = 0;
    g_sceneId = 0;
    g_9bd9f0 = 0;
    g_9bda08 = 0;
    g_9bd9e0 = 0;
    g_9bda10 = 0;
    g_92f350 = 0;
    g_9bd9e8 = 0;
    g_9bdac8 = 0;
    g_9bd9d8 = 0;
    for (i = 0; i < 4; i++) {
        g_9bb820[i] = g_9bb828[i] = 0xFF;
    }
    g_9bdad0 = 0;
    g_9bd9d0 = 0;
    scene_setRankingPages(0, 0);
    side_applyContinueLimit();
    side_resetAll();
}
