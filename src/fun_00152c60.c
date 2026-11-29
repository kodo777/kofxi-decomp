#include "symbols.h"

/* fun_00152c60 0x152C60, 96 bytes */
int stage_applyFadeColors(void)
{
    if (g_stageId < 9) {
        int *p = (int *)FUN_00152ae0(3);
        gfx_setFadeColors(p[0], p[1], p[2]);
    } else {
        gfx_setFadeColors(0, 0, 0);
    }
    return 0;
}
