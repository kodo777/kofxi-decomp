#include "symbols.h"

extern int g_1ddead0;
extern int g_3d40a0;
extern int g_3d4310;
extern int g_1ddff04;
extern int g_1de1158;
extern void FUN_002099d0(void (*fn)(void));
void FUN_00348740(void);

/* FUN_0034d490 0x34D490, 60 bytes: net lobby screen handler (reached through a handler pointer) */
void FUN_0034d490(void)
{
    g_1ddeab8 = (int)&g_1ddff04;
    g_1ddead0 = (int)&g_3d4310;
    g_3d40a0 = (int)&g_1de1158;
    FUN_002099d0(FUN_00348740);
}
