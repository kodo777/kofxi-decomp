#include "symbols.h"

extern __int128 g_1cc2490;
extern __int128 g_1cc25c0;
void FUN_001017f0(void *, void *);
void FUN_00101150(int, int);

/* gfx_uploadUiSlotTexture 0x302330, 224 bytes */
/* desc: Uploads the palette and texture of the numbered texture slot and sends the packet. */
void gfx_uploadUiSlotTexture(int n)
{
    FUN_0010cee0(0);
    FUN_001017f0(g_1cc2180 + n * 0x60, (void *)g_1cb0cb0[n]);
    FUN_00101150(0, 0);
    FUN_001017f0(g_1cc1e80 + n * 0x60, (void *)g_1cb0ce0[n]);
    FUN_00101150(0, 0);
    g_1cc2490 = 0;
    *(int *)&g_1cc2490 = 0x10000012;
    g_1cc25c0 = 0;
    *(int *)&g_1cc25c0 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1cc2490);
}
