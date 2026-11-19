/* NON-MATCHING best attempt: best 99.8%: only addu v0,v0,a1 (idx*160+base) operand order left; call+loop fixed via FUN_0020d030 style (*(__int128**)&g_1c0a490, literal 0x1000a000). p[g*10+1]=0 gives right addu order but the *(int*)&p[..] store then isn't CSE'd; next: 160-byte struct type or ((int*)p)[i*40+4] for the sw */
#include "symbols.h"

extern volatile int g_1cb0c30; /* 0x1CB0C30 */
extern void FUN_0020c0f0();

#define g_1c0a490p (*(__int128 **)&g_1c0a490)

/* FUN_003012f0 0x3012F0, 176 bytes
 * best 99.8%: only `addu v0,v0,a1` (idx*160 + base) comes out as a1,v0.
 * Call/loop now match (style of FUN_0020d030: pointer view of g_1c0a490,
 * literal 0x1000a000). `p[g*10+1] = 0` alone gives the right addu order,
 * but then the `*(int *)&p[...]` store is not CSE'd (extra index math).
 * Untried: 160-byte struct type, `((int *)p)[i*40+4]` for the sw. */
void FUN_003012f0(void)
{
    __int128 *p;
    p = g_1c0a490p;
    *p = 0;
    *(int *)p = g_1cb0c30 * 10 + 0x10000000;
    p = g_1c0a490p;
    p = &p[g_1cb0c30 * 10];
    p[1] = 0;
    *(int *)&p[1] = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, g_1c0a490p);
    while (*(volatile unsigned int *)0x1000a000 & 0x100)
        ;
    FUN_0020c0f0();
}
