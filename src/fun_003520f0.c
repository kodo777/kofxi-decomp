#include "symbols.h"

extern void FUN_00351f90(void);
extern void FUN_00352120(void);
extern void FUN_002099d0(void (*fn)(void));

/* FUN_003520f0 0x3520f0, 48 bytes */
void FUN_003520f0(void)
{
    FUN_00351f90();
    FUN_002099d0(FUN_00352120);
}
