/* NON-MATCHING best attempt: no new gain: local n, pointer-first/store reorder, direct expressions, opt_common_subs/no_branch_likely pragmas stay at 94.7% or worse; 90s -j1 permuter (base 120, best seen 60) produced no score-0 output. */
/* NON-MATCHING best attempt: best 94.7%: lw g_1cb0c60 still after addiu %lo(g_1cc24a0) (target before; only 2 words). Parked phase 3 tried: #pragma opt_propagation off (worse: loop recomputes g_1cc1e80 base), *(volatile int *)&g_1cb0c60 read into n (same 94.7), n = g_1cb0c60*18 before the sq clear (worse, sq moves down). Untried: struct for 0x1cc2490 tag+GsQ buffer, opt_common_subs off, no_branch_likely, permuter. */
#include "symbols.h"

extern __int128 g_1cc2490;
extern unsigned g_1cb0c58;
extern int g_1cb0c60;
void FUN_001017f0(void *, void *);
void FUN_00101150(int, int);

/* gfx_sendTextureSlots 0x3020A0, 304 bytes */
void gfx_sendTextureSlots(void)
{
    unsigned i;
    int n;
    __int128 *p;
    for (i = 0; i < g_1cb0c58; i++) {
        FUN_0010cee0(0);
        FUN_001017f0(g_1cc2180 + i * 0x60, (void *)g_1cb0cb0[i]);
        FUN_00101150(0, 0);
        FUN_001017f0(g_1cc1e80 + i * 0x60, (void *)g_1cb0ce0[i]);
        FUN_00101150(0, 0);
    }
    g_1cc2490 = 0;
    *(int *)&g_1cc2490 = g_1cb0c60 * 18 + 0x10000000;
    p = (__int128 *)&g_1cc24a0[g_1cb0c60 * 18];
    *p = 0;
    *(int *)p = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1cc2490);
}
