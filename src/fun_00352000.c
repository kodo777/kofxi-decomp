#include "symbols.h"

extern int FUN_00351fa0(void);
extern void FUN_00352030(void);
extern void FUN_002099d0(void (*fn)(void));

/* FUN_00352000 0x352000, 48 bytes */
void FUN_00352000(void)
{
    if (FUN_00351fa0() != 0) {
        FUN_002099d0(FUN_00352030);
    }
}
