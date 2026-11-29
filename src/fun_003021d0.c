#include "symbols.h"

extern int g_1cb0ca0, g_1cb0cd8;
extern char g_1cc1e20[], g_1cc1dc0[];
extern __int128 g_1cc2490, g_1cc25c0;
void FUN_001017f0(void *, int);
void FUN_00101150(int, int);

/* gfx_uploadUiSharedTexture 0x3021D0, 176 bytes */
/* desc: Uploads the shared palette and texture used by queued quads flagged 0x10 and sends the packet. */
void gfx_uploadUiSharedTexture(void)
{
    FUN_0010cee0(0);
    FUN_001017f0(g_1cc1e20, g_1cb0ca0);
    FUN_00101150(0, 0);
    FUN_001017f0(g_1cc1dc0, g_1cb0cd8);
    FUN_00101150(0, 0);
    g_1cc2490 = 0;
    *(int *)&g_1cc2490 = 0x10000012;
    g_1cc25c0 = 0;
    *(int *)&g_1cc25c0 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1cc2490);
}
