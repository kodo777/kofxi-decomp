#include "symbols.h"

extern __int128 g_1cc2490, g_1cc25c0;
extern char g_1dde910[], g_1dde970[];
void FUN_001017f0(void *, int);
void FUN_00101150(int, int);

/* gfx_uploadUiEntryTexture 0x302280, 176 bytes */
/* desc: Uploads the palette and texture pointed to by a queued quad entry and sends the packet. */
void gfx_uploadUiEntryTexture(int *arg0)
{
    FUN_0010cee0(0);
    FUN_001017f0(g_1dde910, arg0[16]);
    FUN_00101150(0, 0);
    arg0[16] += 0x400;
    FUN_001017f0(g_1dde970, arg0[16]);
    FUN_00101150(0, 0);
    g_1cc2490 = 0;
    *(int *)&g_1cc2490 = 0x10000012;
    g_1cc25c0 = 0;
    *(int *)&g_1cc25c0 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1cc2490);
}
