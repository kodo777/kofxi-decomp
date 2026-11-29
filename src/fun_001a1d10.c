#include "symbols.h"
extern void FUN_001003d0(void);
extern void FUN_00102508(int);
extern void FUN_00102be8(void);
extern void FUN_00103068(void);

/* sys_initLibs 0x1A1D10, 64 bytes */
/* desc: boot-time library initialisation followed by the game global reset */
void sys_initLibs(void)
{
    FUN_00103068();
    FUN_00102be8();
    FUN_001003d0();
    FUN_00102508(1);
    sys_resetGameGlobals();
}
