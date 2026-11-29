#include "symbols.h"
extern void scene_gotoNext(int a);

/* FUN_003297d0 0x3297D0, 112 bytes */
void FUN_003297d0(int a)
{
    if (FUN_00178460() == 0) {
        FUN_0017a5d0();
    }
    if (FUN_00178460() == 5) {
        scene_gotoNext(a);
        gfx_setFadeColors(0, 0, 0);
    }
}
