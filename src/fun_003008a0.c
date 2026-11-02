#include "symbols.h"

extern unsigned char g_415cf0;
extern void FUN_00300830(void);
extern void FUN_001a1450(void);
extern void FUN_002099d0(void (*fn)(void));

/* FUN_003008a0 0x3008A0, 64 bytes */
void FUN_003008a0(void)
{
    if (g_415cf0 == 0) {
        FUN_001a1450();
        FUN_002099d0(FUN_00300830);
    }
}
