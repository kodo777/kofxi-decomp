#include "symbols.h"

extern signed char FUN_00178460(void);
extern void FUN_0017a5d0(void);
extern void FUN_00155dc0(int a);

/* FUN_0017baa0 0x17BAA0, 128 bytes */
void FUN_0017baa0(int a)
{
    gfx_setFadeColors(0, 0, 0);
    if (FUN_00178460() == 0) {
        FUN_0017a5d0();
    }
    if (FUN_00178460() == 5) {
        FUN_00155dc0(a);
    }
}
