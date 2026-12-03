#include "symbols.h"
void FUN_0030bf00(void *a);

extern unsigned short g_1d21e40;
extern unsigned char g_1d21e38;
extern int g_1d21e08, g_1d21e28, g_1d31e60, g_1d31e68;
extern char g_1d347a0[];
#define g_9bd9c0_f (*(float *)&g_9bd9c0)
void stage_updateTreeTransforms(void *a);
void stage_drawLayers(void *a);
void gfx_drawBlackOverlay(float f);

/* stage_drawFrame 0x30D500, 304 bytes */
/* desc: Per-frame stage render entry called from sys_main: resets counters, updates anims, builds camera and draws all nodes. */
void stage_drawFrame(void)
{
    if (g_1d21e40 == 0) {
        if (g_9e9738 != 0) {
            if (g_1d21e38 == 0) {
                return;
            }
        } else {
            if (g_1d11df0 == 0) {
                g_1d21e38 = 0;
                return;
            }
        }
        g_1d21e30 = 0;
        g_1d21e18 = 0;
        g_1d21e10 = 0;
        g_1d21e08 = 0;
        g_1d31e60 = 0;
        g_1d21e28 = 0;
        g_1d31e68 = -1;
        if (g_9e9738 == 0) {
            stage_updateAnims(g_1d347a0);
        }
        stage_updateTreeTransforms(g_1d347a0);
        FUN_0030bf00(g_1d347a0);
        stage_buildViewMatrices();
        stage_uploadAnimTextures();
        stage_drawLayers(g_1d347a0);
        if (g_9bd9c8 & 2) {
            gfx_drawBlackOverlay(g_9bd9c0_f);
        }
        g_1d21e38 |= 0xF0;
        g_1d11df0 = 0;
    }
}
