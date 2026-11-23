/* NON-MATCHING best attempt: best 86.0%: CW swaps adjacent store pairs, so writing each pair in swapped source order (9bdb10 before 9bdaa0, 9bdb00 before 9bd9f8, sceneId before 9bd9f0, ...) fixed every pair up to 9bd9e8 (71.2% -> 86.0%; volatile and an 0xFF loop vs unrolled changed nothing). Left: target stores 9bd9d8, 9bdad0, 9bd9d0 as single lui/sb interleaved with li v1,255 / move a0,a1; ours still pairs 9bd9d8+9bdad0 in either source order. Next to try: 9bd9d0 before the pair, or the 0xFF loop / call args moved before these three stores */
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
    g_9bdad0 = 0;
    g_9bd9d8 = 0;
    g_9bd9d0 = 0;
    for (i = 0; i < 4; i++) {
        g_9bb828[i] = 0xFF;
        g_9bb820[i] = 0xFF;
    }
    FUN_001307e0(0, 0);
    FUN_0019fdd0();
    FUN_001a0430();
}
