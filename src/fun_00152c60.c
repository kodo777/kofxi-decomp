#include "symbols.h"

/* fun_00152c60 0x152C60, 96 bytes */
/* desc: sets the fade colors from stage data chunk 3, or black for stage ids 9 and up */
int stage_applyFadeColors(void)
{
    if (g_stageId < 9) {
        int *p = (int *)stage_getParamSection(3);
        gfx_setFadeColors(p[0], p[1], p[2]);
    } else {
        gfx_setFadeColors(0, 0, 0);
    }
    return 0;
}
