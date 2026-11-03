#include "symbols.h"

extern signed char FUN_00178460(void);
extern void FUN_0017a5d0(void);
extern void FUN_0019d740(int);

/* fun_00328da0 0x328DA0, 112 bytes */
void FUN_00328da0(int arg)
{
    if (FUN_00178460() == 0) {
        FUN_0017a5d0();
    }
    if (FUN_00178460() == 5) {
        task_initPool();
        scene_change(FUN_0019d740, arg);
    }
}
