/* NON-MATCHING best attempt: best 94.3%: only diff is addiu a1,%lo(g_1da2ab0) scheduled right after sq (ours) vs after lui a3/lui v0 (target); t0/a4 is the same reg. Parked-tier tries (all identical 94.3%): array-of-12 Q view ((Q128_1da (*)[12])g_1da2ab0)[i], no local i (g_1da2a90 read twice), earlier: local temps, operand order, store order. Untried: g_1da2ab0 as a typed struct/Q array in symbols.h, a different FUN_0010cee0 prototype/arg count */
/* this attempt keeps its own declaration of FUN_0010cee0 (it clashes with symbols.h): symbols.h's is renamed out of the way */
#define FUN_0010cee0 FUN_0010cee0_symbols_h
#include "symbols.h"
#undef FUN_0010cee0
extern void FUN_0010cee0(int, void *);

/* FUN_0031ea90 0x31EA90, 160 bytes */
void FUN_0031ea90(void)
{
    Q128_1da *p;
    int i;
    g_1da2aa0 = 0;
    *(unsigned int *)&g_1da2aa0 = g_1da2a90 * 0xC + 0x10000000;
    p = (Q128_1da *)(g_1da2a90 * 0xC0 + g_1da2ab0);
    *p = 0;
    *(unsigned int *)p = 0x70000000;
    FUN_0010cee0(0, p);
    FUN_00102810(g_9be688, &g_1da2aa0);
    while (*(volatile unsigned int *)0x1000a000 & 0x100) ;
}
