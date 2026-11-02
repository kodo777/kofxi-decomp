#include "symbols.h"

/* fun_00152c60 0x152C60, 96 bytes */
int FUN_00152c60(void)
{
    if (g_92f340 < 9) {
        int *p = (int *)FUN_00152ae0(3);
        gfx_setBgColors(p[0], p[1], p[2]);
    } else {
        gfx_setBgColors(0, 0, 0);
    }
    return 0;
}
