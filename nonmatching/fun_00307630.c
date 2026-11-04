/* NON-MATCHING best attempt: best 94.5%: only lui/addiu scheduling of g_700000c0/g_700000d0 address and t0 vs a4 temp differ; raw-address casts for c0 stores gave 85-87% */
#include "symbols.h"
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
