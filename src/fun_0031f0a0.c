#include "symbols.h"
#include "ee_hw.h"

extern __int128 g_1da2a20, g_1da2a80;
extern long g_1da2a30, g_1da2a38;
extern int g_1da2a40, g_1da2a44, g_1da2a48, g_1da2a4c, g_1da2a50, g_1da2a54, g_1da2a58, g_1da2a5c;
extern int g_1da2a60, g_1da2a64, g_1da2a68, g_1da2a6c, g_1da2a70, g_1da2a74, g_1da2a78, g_1da2a7c;

/* gfx_drawBlackOverlay 0x31F0A0, 336 bytes */
/* desc: Sends a full-screen black sprite with the given opacity directly to the GS. */
void gfx_drawBlackOverlay(float f)
{
    g_1da2a20 = 0;
    *(int *)&g_1da2a20 = 0x10000005;
    g_1da2a30 = 0x4023400000008001L;
    g_1da2a38 = 0x5151;
    g_1da2a40 = 0;
    g_1da2a44 = 0;
    g_1da2a48 = 0;
    g_1da2a4c = (int)(128.0f * f);
    g_1da2a50 = 0x6c00;
    g_1da2a54 = 0x7200;
    g_1da2a58 = -1;
    g_1da2a5c = 0;
    g_1da2a60 = 0;
    g_1da2a64 = 0;
    g_1da2a68 = 0;
    g_1da2a6c = (int)(128.0f * f);
    g_1da2a70 = 0x9400;
    g_1da2a74 = 0x8e00;
    g_1da2a78 = -1;
    g_1da2a7c = 0;
    g_1da2a80 = 0;
    *(int *)&g_1da2a80 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1da2a20);
    while (EE_HW_R32(D2_CHCR) & 0x100) {
    }
}
