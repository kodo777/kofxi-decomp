#include "symbols.h"

extern int g_3d40a0;
extern int g_3d41e0;
extern int FUN_002245e8(int a);
extern void FUN_00224c60(int a, int b, int c);
extern void FUN_00345d70(void (*fn)(void), int a, int b, int c);
extern void FUN_00346c60(int a);
extern void FUN_002099d0(SceneFn fn);

/* FUN_00346040 0x346040, 16 bytes */
int FUN_00346040(void)
{
    return FUN_002245e8(g_3d40a0);
}

/* func_00346050 0x346050, 176 bytes */
void func_00346050(void)
{
    int r = FUN_00346040();

    switch (r) {
    case 0:
    case 5:
        FUN_00224c60(g_3d40a0, g_3d40a8, g_3d41e0);
        FUN_00345d70((void (*)(void))FUN_00346040, r, 3600, 1);
        break;
    case 1:
        FUN_002099d0(g_92f78c);
        break;
    case -1:
        FUN_00346c60(1);
        break;
    }
}
