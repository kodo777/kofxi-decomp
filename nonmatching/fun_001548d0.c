/* NON-MATCHING best attempt: best 86.5%: store pairing/scheduling; target hoists li 0xff and move a0/a1 (call args) among the 9bd9f0/9bd9e0 stores, ours schedules them after. Swapped pair order (each pair source-order reversed vs m2c), tried reordering f0/e0/92f350; no lever found for li hoist */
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
    g_9ba1f8 = 0;
    g_9bdb10 = 0;
    g_9bdaa0 = 2;
    g_9bdb00 = 0;
    g_9bd9f8 = 0;
    g_sceneId = 0;
    g_9bd9e8 = 0;
    g_9bda08 = 0;
    g_9bd9d8 = 0;
    g_9bd9e0 = 0;
    g_9bd9f0 = 0;
    g_92f350 = 0;
    g_9bb828[0] = 0xFF;
    g_9bb820[0] = 0xFF;
    g_9bb828[1] = 0xFF;
    g_9bb820[1] = 0xFF;
    g_9bb828[2] = 0xFF;
    g_9bb820[2] = 0xFF;
    g_9bb828[3] = 0xFF;
    g_9bb820[3] = 0xFF;
    FUN_001307e0(0, 0);
    FUN_0019fdd0();
    FUN_001a0430();
}
