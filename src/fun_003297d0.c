#include "symbols.h"

extern signed char FUN_00178460(void);
extern void FUN_0017a5d0(void);
extern void FUN_00155dc0(int a);

/* FUN_003297d0 0x3297D0, 112 bytes */
void FUN_003297d0(int a)
{
    if (FUN_00178460() == 0) {
        FUN_0017a5d0();
    }
    if (FUN_00178460() == 5) {
        FUN_00155dc0(a);
        gfx_setFadeColors(0, 0, 0);
    }
}
