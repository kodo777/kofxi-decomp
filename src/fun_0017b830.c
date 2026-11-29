#include "symbols.h"
extern void scene_gotoNext(int a);

/* scene_TitleMenuExit 0x17B830, 96 bytes */
/* desc: Clears the demo and goes to the next scene from scene_TitleMenu. */
void scene_TitleMenuExit(int a)
{
    if (result_getClearState() == 0) {
        result_startClear();
    }
    if (result_getClearState() == 5) {
        scene_gotoNext(a);
    }
}
