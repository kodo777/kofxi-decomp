/* NON-MATCHING best attempt: best 95.6% (was 86.5%): 0xFF stores as for(i<4){g_9bb828[i]=0xFF;g_9bb820[i]=0xFF;} placed BEFORE the f0/e0/92f350 stores, m2c order for the first part: li 0xff hoist and all pairs now match; only diff is the f0/e0/92f350 block emitted after the 0xFF stores instead of before (target: f0,e0,92f350 then 0xFF stores). Loop after 92f350 = 86.5% (same as explicit stores, li not hoisted, first-part pairs reversed); chained g_9bb820[i]=g_9bb828[i]=0xFF after = 78.8%. Untried: 3 stores inside/around loop in other shapes, do/while, pointer loop, volatile subsets */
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
extern void FUN_001307e0(int, int);
extern void FUN_0019fdd0(void);
extern void FUN_001a0430(void);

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
    FUN_001307e0(0, 0);
    FUN_0019fdd0();
    FUN_001a0430();
}
