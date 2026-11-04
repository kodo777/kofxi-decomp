#include "symbols.h"

extern int FUN_0020f2a8(void *p);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00347010(int);
extern void FUN_00346820(int);
extern int g_1ddead0;
extern int g_3d40a0;
extern int g_3d4310;
extern int g_1ddff04;
extern int g_1de1158;

/* FUN_003467a0 0x3467A0, 128 bytes */
void FUN_003467a0(void)
{
    if (FUN_0020f2a8(&g_1ddff04) > 0) {
        g_1ddeab8 = (int)&g_1ddff04;
        g_1ddead0 = (int)&g_3d4310;
        g_3d40a0 = (int)&g_1de1158;
        FUN_00156350((int)FUN_00347010, FUN_00346820);
    } else {
        FUN_002099d0((void (*)(void))FUN_00346820);
    }
}
