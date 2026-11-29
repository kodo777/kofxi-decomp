#include "symbols.h"
extern void scene_gotoNext(int a);

/* scene_Id200Exit 0x17B650, 96 bytes */
/* desc: Clears the demo and goes to the next scene from scene_Id200. */
void scene_Id200Exit(int a)
{
    if (result_getClearState() == 0) {
        result_startClear();
    }
    if (result_getClearState() == 5) {
        scene_gotoNext(a);
    }
}
