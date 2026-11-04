#include "symbols.h"

void FUN_001527b0(int a);

/* FUN_00156910 0x156910, 128 bytes */
void FUN_00156910(unsigned char a)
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
    FUN_001527b0(0);
}
