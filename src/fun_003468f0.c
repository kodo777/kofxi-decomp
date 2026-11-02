#include "symbols.h"

extern unsigned short FUN_001a3420(int, int, int);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_003469c0(void);

/* FUN_003468f0 0x3468F0, 64 bytes */
void FUN_003468f0(void)
{
    if (FUN_001a3420(3, 0, 0) & 0x2000) {
        FUN_002099d0(FUN_003469c0);
    }
}
