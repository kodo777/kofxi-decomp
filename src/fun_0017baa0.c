#include "symbols.h"
extern void scene_gotoNext(int a);

/* FUN_0017baa0 0x17BAA0, 128 bytes */
void FUN_0017baa0(int a)
{
    gfx_setFadeColors(0, 0, 0);
    if (FUN_00178460() == 0) {
        FUN_0017a5d0();
    }
    if (FUN_00178460() == 5) {
        scene_gotoNext(a);
    }
}
