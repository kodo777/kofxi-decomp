/* NON-MATCHING best attempt: best 81.2%: scheduler interleaves the late d9f8/d9e8/d9d8/d9d0 byte stores into the early pairs (target keeps lui v1/v0 pairs in source order then d9 group after daa0); source reorders, volatile cast, groups tried (6 builds) */
#include "symbols.h"

extern int g_9ba1f8;
extern unsigned char g_9bda08, g_9bdb10, g_9bd9f0, g_9bdaf8, g_9bd9e0, g_9bdb00;
extern short g_92f350;
extern unsigned char g_9bd9f8, g_9bd9e8, g_9bd9d8, g_9bd9d0;
extern void FUN_0019fdd0(int);
extern void FUN_001a0430(void);

/* FUN_00154800 0x154800, 208 bytes */
void FUN_00154800(void)
{
    g_9ba1f8 = 0;
    g_9bda08 = 0;
    g_9bdb10 = 0;
    g_9bd9f0 = 0;
    g_9bdaf8 = 0;
    g_9bd9e0 = 0;
    g_9bdb00 = 0;
    g_92f350 = 0;
    g_9bdaa0 = 2;
    g_9bd9f8 = 0;
    g_9bd9e8 = 0;
    g_9bd9d8 = 0;
    g_9bd9d0 = 0;
    g_9bb828[0] = 0xFF;
    g_9bb820[0] = 0xFF;
    g_9bb828[1] = 0xFF;
    g_9bb820[1] = 0xFF;
    g_9bb828[2] = 0xFF;
    g_9bb820[2] = 0xFF;
    g_9bb828[3] = 0xFF;
    g_9bb820[3] = 0xFF;
    FUN_0019fdd0(2);
    FUN_001a0430();
}
