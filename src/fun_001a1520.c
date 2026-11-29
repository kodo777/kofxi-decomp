#include "symbols.h"
extern void FUN_001b3f90(int);

/* sys_vsyncExitCallback 0x1A1520, 48 bytes */
/* desc: Interrupt callback installed during file system setup that runs one library handler and then does sync/ei. */
int sys_vsyncExitCallback(void)
{
    FUN_001b3f90(0);
    __asm__ __volatile__("sync\n ei\n");
    return 0;
}
