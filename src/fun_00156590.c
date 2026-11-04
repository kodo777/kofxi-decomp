#include "symbols.h"

extern void FUN_00173920(int a);
extern void FUN_00186e10(int a);
extern void FUN_00193de0(int a);
extern void FUN_001897f0(int a);

/* FUN_00156590 0x156590, 80 bytes */
int FUN_00156590(int unused, int arg)
{
    FUN_00173920(arg);
    FUN_00186e10(arg);
    FUN_00193de0(arg);
    FUN_001897f0(arg);
    return 0x80;
}
