/* NON-MATCHING best attempt: best 86.1%: unchanged. Rule part broken: after colouring the target has li v1,255 + move a0/a1 before the last three zero stores (so d9d8/dad0/d9d0 are single lui v0/sb), ours pairs dad0/d9d0 on v1/v0 first; so before colouring li 255 must be earlier than the lui of the last stores (rule 3 height or rule 1 latest-start), not a statement-order tie. Tried 2026-12-13 (all 86.1%, no change): 0xFF in a local set before the last stores (constant propagated), chained g_9bb820[i]=g_9bb828[i]=0xFF, chained g_9bd9d8=g_9bdad0=g_9bd9d0=0. Next: no_branch_likely/opt_common_subs pragmas, call args from globals/locals that cannot be propagated, unsigned char loop index, pointer walk for the 0xFF loop */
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
    g_9bd9d8 = g_9bdad0 = g_9bd9d0 = 0;
    for (i = 0; i < 4; i++) {
        g_9bb820[i] = g_9bb828[i] = 0xFF;
    }
    scene_setRankingPages(0, 0);
    side_applyContinueLimit();
    side_resetAll();
}
