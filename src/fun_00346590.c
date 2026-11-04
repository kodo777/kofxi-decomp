#include "symbols.h"

extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00344380(void);

/* FUN_00346590 0x346590, 80 bytes */
void FUN_00346590(void)
{
    int r = FUN_00221a58(g_3d40a8);
    if (r != 8) {
        if (r != 7)
            return;
    }
    FUN_001a39a0();
    FUN_002099d0(FUN_00344380);
}
