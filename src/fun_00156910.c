#include "symbols.h"

/* fx_setScreenColor 0x156910, 128 bytes */
/* desc: sets all three fade colours to black, white or red by mode */
void fx_setScreenColor(unsigned char a)
{
    switch (a) {
    case 2:
        gfx_setFadeColors(0xFFFF0000, 0xFFFF0000, 0xFFFF0000);
        break;
    case 1:
        gfx_setFadeColors(-1, -1, -1);
        break;
    default:
        gfx_setFadeColors(0xFF000000, 0xFF000000, 0xFF000000);
        break;
    }
    stage_setEnabled(0);
}
