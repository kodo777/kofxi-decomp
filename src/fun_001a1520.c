#include "symbols.h"

extern void FUN_001b3f90(int);

/* FUN_001a1520 0x1A1520, 48 bytes */
int FUN_001a1520(void)
{
    FUN_001b3f90(0);
    __asm__ __volatile__("sync\n ei\n");
    return 0;
}
