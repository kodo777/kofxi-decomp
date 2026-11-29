#include "symbols.h"
extern void scene_gotoNext(int a);

/* scene_TitleToDemoExit 0x3297D0, 112 bytes */
/* desc: Exit state of scene_TitleToDemo that runs the result clear and moves to the next scene. */
void scene_TitleToDemoExit(int a)
{
    if (result_getClearState() == 0) {
        result_startClear();
    }
    if (result_getClearState() == 5) {
        scene_gotoNext(a);
        gfx_setFadeColors(0, 0, 0);
    }
}
