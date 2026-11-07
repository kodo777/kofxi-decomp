#include "symbols.h"

extern int FUN_0010cb50(void);
extern void FUN_0010caf0(int, int);
extern void FUN_00300e50(void);
extern void FUN_00300f30(void);
extern void FUN_001a4910(void);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00344310(void);
extern void D_3441F0(int);

/* FUN_003441d0 0x3441D0 */
void FUN_003441d0(void)
{
    FUN_00156350((int)FUN_00300e50, (SceneFn)D_3441F0);
}

/* 0x3441F0 */
void D_3441F0(int a)
{
    FUN_0010caf0(FUN_0010cb50(), 0x25);
    FUN_00300f30();
    g_9e9738 = 0;
    task_initPool();
    g_1dfbeb0 = 0;
    g_1dfbeb4 = 0;
    g_1dfbeb8 = 0;
    gfx_setFadeColors(0, 0, 0);
    g_9e9478 = 1;
    FUN_001a4610(0);
    FUN_001a4910();
    g_9bd9c0 = 0;
    FUN_002099d0(FUN_00344310);
}
