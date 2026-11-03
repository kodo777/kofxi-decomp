#include "symbols.h"

extern char FUN_00178460(void);
extern void FUN_0017a5d0(void);
extern void FUN_00155dc0(int a);

/* fun_0017bca0 0x17BCA0, 112 bytes */
void FUN_0017bca0(int a)
{
    if (FUN_00178460() == 0) {
        FUN_0017a5d0();
    }
    if (FUN_00178460() == 5) {
        FUN_00155dc0(a);
        gfx_setFadeColors(0, 0, 0);
    }
}
