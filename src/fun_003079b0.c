#include "symbols.h"
extern void gfx_playLogoSequence(int a);
void func_003079C0(int a);

/* gfx_drawStillCallback 0x3079B0, 80 bytes (stub + func_003079C0 at 0x3079C0) */
/* desc: Callback that redraws the still image tiles. */
void gfx_drawStillCallback(void)
{
    gfx_drawStillImageTiles();
}

void func_003079C0(int a)
{
    gfx_playLogoSequence(a);
    g_9e9728 = 0;
    scene_change(scene_ReturnToTitle, a);
}
