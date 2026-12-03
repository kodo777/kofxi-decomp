/* NON-MATCHING best attempt: best 81.2%: pragma sweep gives base 9 words on every setting; chained d9 assignment (d9d0=d9d8=d9e8=d9f8=0) byte-identical to plain stores (order fed to scheduler irrelevant). New: all addresses d9d0..db10 + daa0 are d9d0 + 8k; writing them as ((u8*)&g_9bd9d0)[off] keeps ALL stores in source order (d9f8/d9d8 no longer hoisted) but loses the lui-pair interleave (luis for +0x28/+0x8 hoisted to the top, single lui/sb pairs) and drops to ~72-81%; only d9d0..d9f8 as the array (da08/db10/daf8/db00/daa0 separate) = 72.5%. So the d9 hoist is alias-based, and the target looks like an object whose stores are ordered but whose luis pair: untried: a real struct/array type (u8 x[N][8] or struct {u8 f; u8 pad[7];} g[]) declared in include/ for 0x9bd9d0..0x9bdb17, accessed as g[k].f, or a 2-D view with the first-group/second-group split elsewhere */
/* (code below = the 81.2% version; the 72.5% mixed-array variant: d9f0/d9e0/d9f8/d9e8/d9d8/d9d0 as ((u8*)&g_9bd9d0)[off]) */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define side_applyContinueLimit FUN_0019fdd0_shared_h
#define side_resetAll FUN_001a0430_shared_h
#include "symbols.h"
#undef side_applyContinueLimit
#undef side_resetAll

extern int g_9ba1f8;
extern unsigned char g_9bda08, g_9bdb10, g_9bd9f0, g_9bdaf8, g_9bd9e0, g_9bdb00;
extern short g_92f350;
extern unsigned char g_9bd9f8, g_9bd9e8, g_9bd9d8, g_9bd9d0;
extern void side_applyContinueLimit(int);
extern void side_resetAll(void);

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
    side_applyContinueLimit(2);
    side_resetAll();
}
