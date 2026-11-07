#include "symbols.h"

#define g_9bd9c0f (*(float *)&g_9bd9c0)
extern void FUN_002099d0(SceneFn fn);
extern void FUN_00343420(void);

/* FUN_00343460 0x343460 */
void FUN_00343460(int a)
{
    g_frameA = 40;
    FUN_00156350((int)FUN_00343420, (SceneFn)a);
}

/* func_00343480 0x343480 */
void func_00343480(void)
{
    g_frameA = g_frameA - 1;
    if (g_9bd9c0f > 0.0f) {
        g_9bd9c0f = g_9bd9c0f - 0.05f;
        if (g_9bd9c0f < 0.0f) {
            g_9bd9c0f = 0.0f;
        }
    }
    if (g_frameA <= 0) {
        g_9bd9c0 = 0;
        FUN_002099d0(g_92f78c);
    }
}
