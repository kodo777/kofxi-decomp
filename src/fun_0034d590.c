#include "symbols.h"

extern int g_1ddead0;
extern int g_3d40a0;
extern int g_3d4310;
extern int g_1ddff04;
extern int g_1de1158;
void func_00346F30(void);
void FUN_0034d5e0(void);

/* FUN_0034d590 0x34D590, 68 bytes: net lobby screen handler (reached through a handler pointer) */
void FUN_0034d590(void)
{
    g_1ddeab8 = (int)&g_1ddff04;
    g_1ddead0 = (int)&g_3d4310;
    g_3d40a0 = (int)&g_1de1158;
    scene_setCurrentAndNext((int)func_00346F30, (SceneFn)FUN_0034d5e0);
}
