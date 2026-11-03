#include "symbols.h"

extern void func_00343480(int);
extern void FUN_002099d0(SceneFn fn);

/* fun_00343510 0x343510, 112 bytes */
void FUN_00343510(int a)
{
    g_frameA = 40;
    g_9bd9c0 = 0x3f800000;
    FUN_00156350((int)func_00343480, (SceneFn)a);
}

void func_00343540(void)
{
    g_frameA = g_frameA - 1;
    if (g_frameA < -39) {
        FUN_002099d0(g_92f78c);
    }
}
