#include "symbols.h"

extern int FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00348740(void);

/* fun_0034b0d0 0x34B0D0, 80 bytes */
void FUN_0034b0d0(void)
{
    if (FUN_001a3420(3, 0, 0x2000)) {
        FUN_0014e3f0(0x126, 0);
        FUN_002099d0(FUN_00348740);
    }
}
