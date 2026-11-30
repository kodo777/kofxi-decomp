#include "symbols.h"

extern void sys_swapIopModules(void);
extern void FUN_002099d0(void (*fn)(void));

/* FUN_00346460 0x346460, 48 bytes */
void FUN_00346460(void)
{
    sys_swapIopModules();
    FUN_002099d0(FUN_00344380);
}
