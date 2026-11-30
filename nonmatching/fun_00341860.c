/* NON-MATCHING best attempt: best 99.7%: only addu operand order at 0x3418b8 (target addu v0,v0(scaled idx),a1(ptr); ptr loaded first). CW seems to put the pointer operand first in every form tried. Earlier: (__int128*)g[idx*12+1] (extra insns), &g[idx*192+16], (__int128*)g+idx*12 temp, int q=idx*192;q+=(int)g. 2026-11-26 Opus parked retry also tried (none better): q=g;q+=idx*192 (99.7 same), (char*)(idx*192+(int)g) (99.7 same), *(char*volatile*)&g reload (99.7 same), &((S192*)g)[idx] struct-of-192 and ((char(*)[192])g)[idx] (98.5: idx loaded first, addu ptr,scaled), (int*)g+idx*48 (98.5 same). Not tried: register keyword, permuter with stmt reordering, per-function pragmas */
#include "symbols.h"

/* FUN_00341860 0x341860, 176 bytes */
void FUN_00341860(void)
{
    char *p;
    char *q;

    *(__int128 *)g_1ddea48 = 0;
    *(int *)g_1ddea48 = g_1dde900 * 12 + 0x10000000;
    q = g_1ddea48;
    q = g_1dde900 * 192 + q;
    *(__int128 *)(q + 16) = 0;
    *(int *)(q + 16) = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, g_1ddea48);
    while (g_1000a000 & 0x100) {
    }
    scene_GalleryViewerResetPacket();
}
