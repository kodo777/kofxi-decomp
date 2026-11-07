#include "symbols.h"

#define g_9bd9c0f (*(float *)&g_9bd9c0)
extern void FUN_002099d0(SceneFn fn);
extern void func_00343540(void);

/* FUN_00343580 0x343580 */
void FUN_00343580(int a)
{
    g_frameA = 0;
    FUN_00156350((int)func_00343540, (SceneFn)a);
}

/* func_003435A0 0x3435a0 */
void func_003435A0(void)
{
    g_frameA = g_frameA - 1;
    g_9bd9c0f = g_9bd9c0f + 0.05f;
    if (g_9bd9c0f > 1.0f) {
        g_9bd9c0f = 1.0f;
        FUN_002099d0(g_92f78c);
    }
    if (g_frameA < -39) {
        FUN_002099d0(g_92f78c);
    }
}
