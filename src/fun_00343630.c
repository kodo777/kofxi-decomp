#include "symbols.h"

#define g_9bd9c0f (*(float *)&g_9bd9c0)
extern void FUN_002099d0(SceneFn fn);
extern void func_003435A0(void);

/* FUN_00343630 0x343630 */
void FUN_00343630(int a)
{
    g_frameA = 0;
    g_9bd9c0 = 0;
    FUN_00156350((int)func_003435A0, (SceneFn)a);
}

/* FUN_00343650 0x343650 */
void FUN_00343650(int unused)
{
    g_frameA = g_frameA - 1;
    g_9bd9c0f = g_9bd9c0f + 0.01f;
    if (g_9bd9c0f > 1.0f) {
        g_9bd9c0f = 1.0f;
        FUN_002099d0(g_92f78c);
    }
    if (g_frameA < -39) {
        g_frameA = -40;
    }
}
