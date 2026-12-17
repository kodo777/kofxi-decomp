#include "symbols.h"
#include "ee_hw.h"

extern volatile int g_1cb0c30;

#define g_1c0a490p (*(__int128 **)&g_1c0a490)

/* menu_flushMessageTiles 0x3012F0, 176 bytes
 * best 99.8%: only `addu v0,v0,a1` (idx*160 + base) comes out as a1,v0.
 * Call/loop now match (style of FUN_0020d030: pointer view of g_1c0a490,
 * literal 0x1000a000). `p[g*10+1] = 0` alone gives the right addu order,
 * but then the `*(int *)&p[...]` store is not CSE'd (extra index math).
 * Untried: 160-byte struct type, `((int *)p)[i*40+4]` for the sw. */
/* desc: Terminates the batched message tile packet, sends it by DMA and waits for it to finish. */
void menu_flushMessageTiles(void)
{
    __int128 *p;
    p = g_1c0a490p;
    *p = 0;
    *(int *)p = g_1cb0c30 * 10 + 0x10000000;
    {
        int i;
        p = g_1c0a490p;
        i = g_1cb0c30;
        p[i * 10 + 1] = 0;
        ((int *)p)[i * 40 + 4] = 0x70000000;
    }
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, g_1c0a490p);
    while (EE_HW_R32(D2_CHCR) & 0x100)
        ;
    FUN_0020c0f0();
}
