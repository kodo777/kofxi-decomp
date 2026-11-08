/* NON-MATCHING best attempt: best 71.5%: all stores correct but scheduler pairs lui/sb differently (target: sw 9ba1f8 after li a0,2 then pairs starting at 9bdaa0/9bdb10); tried volatile casts on int/short/char stores, moving g_9bdaa0=2 first */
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
void FUN_001307e0(unsigned char a, unsigned char b);
void FUN_0019fdd0(void);
void FUN_001a0430(void);

/* FUN_00154700 0x154700, 256 bytes */
void FUN_00154700(void)
{
    g_9ba1f8 = 0;
    *(volatile unsigned char *)&g_9bdaa0 = 2;
    *(volatile unsigned char *)&g_9bdb10 = 0;
    g_9bd9f8 = 0;
    g_9bdb00 = 0;
    g_9bd9f0 = 0;
    g_sceneId = 0;
    g_9bd9e0 = 0;
    g_9bda08 = 0;
    *(volatile short *)&g_92f350 = 0;
    *(volatile int *)&g_9bda10 = 0;
    g_9bdac8 = 0;
    g_9bd9e8 = 0;
    g_9bd9d8 = 0;
    g_9bdad0 = 0;
    g_9bd9d0 = 0;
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
