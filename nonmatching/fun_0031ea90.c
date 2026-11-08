/* NON-MATCHING best attempt: best 94.3%: sq zero via 'typedef int Q __attribute__((mode(TI)))' works; remaining diff is scheduling of lui a3/lui v0/addiu a1 (g_1da2ab0 addiu emitted early vs after lw g_1da2a90). Tried local temps, operand order, store order. */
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
    i = g_1da2a90;
    *(unsigned int *)&g_1da2aa0 = i * 0xC + 0x10000000;
    p = (Q128_1da *)(i * 0xC0 + g_1da2ab0);
    *p = 0;
    *(unsigned int *)p = 0x70000000;
    FUN_0010cee0(0, p);
    FUN_00102810(g_9be688, &g_1da2aa0);
    while (*(volatile unsigned int *)0x1000a000 & 0x100) ;
}
