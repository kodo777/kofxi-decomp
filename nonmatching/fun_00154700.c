/* NON-MATCHING best attempt: best 98.1% (was 86.1%): put only g_9bd9d8 = 0 before the 4-trip 0xFF loop and leave g_9bdad0 = 0; g_9bd9d0 = 0 after the loop (breaking the chained assignment). Target schedule now matches through the FF unrolling and only differs in dad0/d9d0 being emitted after the FF stores instead of before them, plus D_009BB reloc naming. */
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
