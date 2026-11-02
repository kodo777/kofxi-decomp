#include "symbols.h"

extern void FUN_00300f30(void);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_003504f0(void);
extern unsigned short g_1dfbe96;

/* FUN_003504b0 0x3504b0, 64 bytes */
void FUN_003504b0(void)
{
    FUN_00300f30();
    g_1dfbe96 = 1200;
    FUN_002099d0(FUN_003504f0);
}
