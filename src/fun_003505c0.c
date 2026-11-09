#include "symbols.h"

extern int g_1ddfe50;
void FUN_002099d0(void *p);
void task_setOrCreate(void *p, int v);
void FUN_00300f30(void);
void FUN_00346f10(void);
void FUN_001a4910(void);
void FUN_003433f0(void);
void func_003505E0(void);
void FUN_003506e0(void);
void FUN_0034e0e0(void);

/* FUN_003505c0 0x3505C0, 288 bytes (two functions: 0x3505c0 and 0x3505e0) */
void FUN_003505c0(void)
{
    g_9e9478 = 0x100;
    g_1ddfe50 = 0;
    FUN_002099d0(func_003505E0);
}

void func_003505E0(void)
{
    int buf[21];

    FUN_00300f30();
    g_9e9738 = 0;
    task_initPool();
    g_1dfbeb0 = 0;
    g_1dfbeb4 = 0;
    g_1dfbeb8 = 0;
    gfx_setFadeColors(0, 0, 0);
    FUN_00346f10();
    slots_releaseAll();
    slots_resetGlobals();
    FUN_001a4610(0);
    FUN_001a4910();
    g_9bd9c0 = 0;
    task_setOrCreate(FUN_003433f0, 0);
    FUN_001272d8(buf, 0, 84);
    buf[0] = g_3d40b0;
    buf[1] = 1;
    buf[2] = 1;
    FUN_0020fe58(g_1ddeab8, 4416, buf, 84);
    if (g_1dfbea9)
        FUN_00347260(FUN_003506e0);
    else
        FUN_00347260(FUN_0034e0e0);
}
