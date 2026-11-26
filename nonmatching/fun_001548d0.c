/* NON-MATCHING best attempt: best 95.6% (saved loop-before shape). Session 2026-11-27: with the loop AFTER the zero stores, the first-part pairs come out swapped; writing each pair swapped in source (db10,daa0,db00,d9f8,sceneId,d9e8,da08,d9d8, then e0,f0,92f350, then loop) fixes all 9 first-part stores = 86.5%; remaining diff: li v1,0xff emitted after f0/e0 (target hoists it before f0, so f0/e0/92f350 use v0 only, no v1 pair). Tried: 3 zero stores inside loop body 78.8%, do/while after 78.8%, local c=0xFF before the zero stores no change, opt_propagation off 57%. Untried: loop-before shape with stores split across two loops / first iteration peeled, scheduling pragmas, volatile on f0/e0/92f350 */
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

/* 86.5% variant (loop after, pairs written swapped; only the li 0xff hoist differs):
    g_9ba1f8 = 0; g_9bdb10 = 0; g_9bdaa0 = 2; g_9bdb00 = 0; g_9bd9f8 = 0;
    g_sceneId = 0; g_9bd9e8 = 0; g_9bda08 = 0; g_9bd9d8 = 0;
    g_9bd9e0 = 0; g_9bd9f0 = 0; g_92f350 = 0;
    for (i = 0; i < 4; i++) { g_9bb828[i] = 0xFF; g_9bb820[i] = 0xFF; }
*/
