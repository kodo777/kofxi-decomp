#include "symbols.h"

extern int FUN_0020f2a8(void *p);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00347010(int);
extern void FUN_003469c0(int);
extern int g_1ddead0;
extern int g_3d40a0;
extern int g_3d4420;
extern int g_1ddff04;
extern int g_1ddff88;
extern int g_1de21d0;

/* FUN_00346820 0x346820, 128 bytes */
void FUN_00346820(void)
{
    if (FUN_0020f2a8(&g_1ddff04) > 0) {
        g_1ddeab8 = (int)&g_1ddff88;
        g_1ddead0 = (int)&g_3d4420;
        g_3d40a0 = (int)&g_1de21d0;
        FUN_00156350((int)FUN_00347010, FUN_003469c0);
    } else {
        FUN_002099d0((void (*)(void))FUN_003469c0);
    }
}
