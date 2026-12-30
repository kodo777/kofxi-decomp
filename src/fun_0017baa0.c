#include "symbols.h"
extern void scene_gotoNext(int a);

/* FUN_0017baa0 0x17BAA0, 128 bytes */
/* desc: Exit state for scene id 4: sets the fade colours to black, runs the result clear and goes to the next scene. */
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
