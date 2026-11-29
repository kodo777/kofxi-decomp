#include "symbols.h"

/* FUN_00207ca0 0x207CA0, 80 bytes */
void FUN_00207ca0(void)
{
    stage_requestDraw();
    if (g_1dde818 != 0) {
        FUN_0020a3a0();
        return;
    }
    gfx_drawUiFullScreenImage();
}
