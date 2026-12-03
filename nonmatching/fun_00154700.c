/* NON-MATCHING best attempt: best 86.1%: d9d0 before dad0/d9d8 (86.0->86.1); ours still pairs the last two stores (lui v1/lui v0) before li v1,255, target hoists li v1,255 + move a0/a1 so the last 3 stores are single lui v0/sb. Tried: 0xFF loop before the last stores (69.8%, every pair shifts), #pragma opt_propagation off (48.5%, loop not unrolled). Next: no_branch_likely/opt_common_subs pragmas, 0xFF in a local, call args in locals before the stores */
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
    g_9bd9d0 = 0;
    g_9bdad0 = 0;
    g_9bd9d8 = 0;
    for (i = 0; i < 4; i++) {
        g_9bb828[i] = 0xFF;
        g_9bb820[i] = 0xFF;
    }
    scene_setRankingPages(0, 0);
    side_applyContinueLimit();
    side_resetAll();
}
