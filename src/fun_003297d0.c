#include "symbols.h"
extern void scene_gotoNext(int a);

/* FUN_003297d0 0x3297D0, 112 bytes */
void FUN_003297d0(int a)
{
    if (result_getClearState() == 0) {
        result_startClear();
    }
    if (result_getClearState() == 5) {
        scene_gotoNext(a);
        gfx_setFadeColors(0, 0, 0);
    }
}
