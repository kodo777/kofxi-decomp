/* NON-MATCHING best attempt: best 94.5%: only addiu %lo(g_700000d0) scheduled before lui 0x1000 (target: after lui v0 hi(g_1d11db0)). Retry tried: separate g_1d11db0*12/*192 exprs (94.5%, same), raw 0x700000d0 (95.4% but 156 bytes, ori+CSE lui), (__int128*)g_700000d0 + n (92.8%), computing p before the c0 stores (worse). Untried: struct for scratchpad c0/d0, volatile c0, permuter */
/* this attempt keeps its own declaration of FUN_0010cee0 (it clashes with symbols.h): symbols.h's is renamed out of the way */
#define FUN_0010cee0 FUN_0010cee0_symbols_h
#include "symbols.h"
#undef FUN_0010cee0
extern void FUN_0010cee0(int, void *);

/* FUN_00307630 0x307630, 160 bytes */
void FUN_00307630(void)
{
    int *p;
    int off;
    g_700000c0 = 0;
    off = g_1d11db0 * 12;
    *(int *)&g_700000c0 = off + 0x10000000;
    p = (int *)(g_700000d0 + off * 16);
    *(__int128 *)p = 0;
    *p = 0x70000000;
    FUN_0010cee0(0, p);
    FUN_00102810(g_9be688, &g_700000c0);
    while (*(volatile int *)0x1000A000 & 0x100) {}
    FUN_00307610();
}
