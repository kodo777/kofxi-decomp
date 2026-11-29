#include "symbols.h"

/* fun_00328da0 0x328DA0, 112 bytes */
void FUN_00328da0(int arg)
{
    if (result_getClearState() == 0) {
        result_startClear();
    }
    if (result_getClearState() == 5) {
        task_initPool();
        scene_change(scene_dispatchNext, arg);
    }
}
