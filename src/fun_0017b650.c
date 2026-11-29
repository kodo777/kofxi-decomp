#include "symbols.h"
extern void scene_gotoNext(int a);

/* FUN_0017b650 0x17B650, 96 bytes */
void FUN_0017b650(int a)
{
    if (FUN_00178460() == 0) {
        FUN_0017a5d0();
    }
    if (FUN_00178460() == 5) {
        scene_gotoNext(a);
    }
}
