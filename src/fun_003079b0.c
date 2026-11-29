#include "symbols.h"
extern void FUN_00307870(int a);
void func_003079C0(int a);

/* gfx_drawStillCallback 0x3079B0, 80 bytes (stub + func_003079C0 at 0x3079C0) */
/* desc: Callback that redraws the still image tiles. */
void gfx_drawStillCallback(void)
{
    FUN_003076d0();
}

void func_003079C0(int a)
{
    FUN_00307870(a);
    g_9e9728 = 0;
    scene_change(scene_ReturnToTitle, a);
}
