#include "symbols.h"
extern void scene_gotoNext(int a);

/* fun_0017bca0 0x17BCA0, 112 bytes */
void FUN_0017bca0(int a)
{
    if (result_getClearState() == 0) {
        result_startClear();
    }
    if (result_getClearState() == 5) {
        scene_gotoNext(a);
        gfx_setFadeColors(0, 0, 0);
    }
}
