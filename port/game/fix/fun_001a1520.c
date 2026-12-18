/* port: sys_vsyncExitCallback (0x1A1520); `sync; ei` dropped as in fun_0014ac40.c. */
#include "symbols.h"
extern void FUN_001b3f90(int);
int sys_vsyncExitCallback(void)
{
    FUN_001b3f90(0);
    return 0;
}
