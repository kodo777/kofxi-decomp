#include "symbols.h"
extern void scene_gotoNext(int a);

/* FUN_0017baa0 0x17BAA0, 128 bytes */
void FUN_0017baa0(int a)
{
    gfx_setFadeColors(0, 0, 0);
    if (result_getClearState() == 0) {
        result_startClear();
    }
    if (result_getClearState() == 5) {
        scene_gotoNext(a);
    }
}
