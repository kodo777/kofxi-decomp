#include "symbols.h"

extern unsigned short FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_003464b0(void);

/* FUN_00346970 0x346970, 80 bytes */
void FUN_00346970(void)
{
    if (FUN_001a3420(3, 0, 0) & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        FUN_002099d0(FUN_003464b0);
    }
}
