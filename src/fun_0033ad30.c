#include "symbols.h"

extern signed char g_3d2db0[];
extern void FUN_001543f0(int a);
extern void FUN_0014b510(char a);

/* FUN_0033ad30 0x33AD30, 128 bytes */
void FUN_0033ad30(void)
{
    if (g_1dde871 != g_practice.o9 && g_practice.o9 != 0x11 && g_9e95c8 == 0) {
        task_initPool();
        FUN_001543f0(g_3d2db0[g_practice.o9]);
        FUN_0014b510(g_92f340);
    }
}
