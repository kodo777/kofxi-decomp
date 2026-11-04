#include "symbols.h"

extern void FUN_001a39a0(void);
extern void FUN_00344380(void);
extern void FUN_002099d0(void (*fn)(void));

/* FUN_00346460 0x346460, 48 bytes */
void FUN_00346460(void)
{
    FUN_001a39a0();
    FUN_002099d0(FUN_00344380);
}
