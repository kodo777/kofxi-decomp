/* NON-MATCHING best attempt: best 81.2%: target = all stores in source order (second half v0-only only because v1 holds 0xFF); ours hoists d9f8/d9d8/d9f0.. into the early pairs identically for: 4-iter loop for 0xFF stores, static inline helper for d9+0xFF group, and *(volatile T*)& casts on EVERY store (still reordered, so not the scheduler's alias analysis: likely front-end/declaration-order effect; untried: declaring the d9 globals in this unit / extern declaration order, #pragma scheduling off) */
#include "symbols.h"

extern int g_9ba1f8;
extern unsigned char g_9bda08, g_9bdb10, g_9bd9f0, g_9bdaf8, g_9bd9e0, g_9bdb00;
extern short g_92f350;
extern unsigned char g_9bd9f8, g_9bd9e8, g_9bd9d8, g_9bd9d0;
extern void FUN_0019fdd0(int);
extern void FUN_001a0430(void);

#define VB(x) (*(volatile unsigned char *)&(x))

/* FUN_00154800 0x154800, 208 bytes */
void FUN_00154800(void)
{
    *(volatile int *)&g_9ba1f8 = 0;
    VB(g_9bda08) = 0;
    VB(g_9bdb10) = 0;
    VB(g_9bd9f0) = 0;
    VB(g_9bdaf8) = 0;
    VB(g_9bd9e0) = 0;
    VB(g_9bdb00) = 0;
    *(volatile short *)&g_92f350 = 0;
    VB(g_9bdaa0) = 2;
    VB(g_9bd9f8) = 0;
    VB(g_9bd9e8) = 0;
    VB(g_9bd9d8) = 0;
    VB(g_9bd9d0) = 0;
    VB(g_9bb828[0]) = 0xFF;
    VB(g_9bb820[0]) = 0xFF;
    VB(g_9bb828[1]) = 0xFF;
    VB(g_9bb820[1]) = 0xFF;
    VB(g_9bb828[2]) = 0xFF;
    VB(g_9bb820[2]) = 0xFF;
    VB(g_9bb828[3]) = 0xFF;
    VB(g_9bb820[3]) = 0xFF;
    FUN_0019fdd0(2);
    FUN_001a0430();
}
