/* NON-MATCHING best attempt: best 81.2%: phase 2026-12-11: three more no-ops, all byte-identical to the 81.2% build: (1) every byte store written as *(volatile u8*)&g (CW folds the cast, no change), (2) extern declaration order d9d8,d9f8,d9e8 first (no change), (3) the 0xFF stores as for(i<4){b828[i]=b820[i]=...} loop (unrolled identically). Which rule breaks: target is plain statement order (ties keep source order) with post-colouring lui pairs; ours pulls d9f8 and d9d8 (only those two, not d9e8/d9d0) to the first two pair slots. Volatile and decl order have no effect, so it is not memory/alias ordering: some scheduler priority (rule 1 latest-start or 2 uncovered successors) differs for those two stores, or the register-full mode before colouring. Untried: look in the pre-colouring dump for what d9f8/d9d8 depend on; the real struct type in include/ for 0x9bd9d0..0x9bdb17 (still untried) */
/* (code below = the 81.2% version; the 72.5% mixed-array variant: d9f0/d9e0/d9f8/d9e8/d9d8/d9d0 as ((u8*)&g_9bd9d0)[off]) */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define side_applyContinueLimit FUN_0019fdd0_shared_h
#define side_resetAll FUN_001a0430_shared_h
#include "symbols.h"
#undef side_applyContinueLimit
#undef side_resetAll

extern unsigned char g_9bd9d8;
extern unsigned char g_9bd9f8;
extern unsigned char g_9bd9e8;
extern int g_9ba1f8;
extern unsigned char g_9bda08, g_9bd9f0, g_9bdaf8, g_9bd9e0;
extern short g_92f350;
extern void side_applyContinueLimit(int);
extern void side_resetAll(void);

#define V(x) (*(volatile unsigned char *)&(x))

/* FUN_00154800 0x154800, 208 bytes */
void FUN_00154800(void)
{
    int i;

    g_9ba1f8 = 0;
    V(g_9bda08) = 0;
    V(g_9bdb10) = 0;
    V(g_9bd9f0) = 0;
    V(g_9bdaf8) = 0;
    V(g_9bd9e0) = 0;
    V(g_9bdb00) = 0;
    g_92f350 = 0;
    V(g_9bdaa0) = 2;
    V(g_9bd9f8) = 0;
    V(g_9bd9e8) = 0;
    V(g_9bd9d8) = 0;
    V(g_9bd9d0) = 0;
    for (i = 0; i < 4; i++) {
        g_9bb828[i] = 0xFF;
        g_9bb820[i] = 0xFF;
    }
    side_applyContinueLimit(2);
    side_resetAll();
}
