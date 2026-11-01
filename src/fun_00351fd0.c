#include "symbols.h"

extern void FUN_00351f90(void);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00352000(void);

/* FUN_00351fd0 0x351FD0, 48 bytes */
void FUN_00351fd0(void)
{
    FUN_00351f90();
    FUN_002099d0(FUN_00352000);
}
