#include "symbols.h"

extern void FUN_001b3f90(int);

/* FUN_0014ac40 0x14AC40, 48 bytes */
void FUN_0014ac40(void)
{
    FUN_001b3f90(0);
    __asm__ __volatile__("sync\n ei\n");
}
