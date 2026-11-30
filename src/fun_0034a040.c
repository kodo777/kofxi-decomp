#include "symbols.h"

extern int g_1dfbe80;

/* fun_0034a040 0x34A040, 112 bytes */
void FUN_0034a040(int idx)
{
    int *p = &g_1dfbeb0 + idx;

    if (*p != 0) {
        task_destroy(*p);
        *p = 0;
    }
}

void FUN_0034a090(void)
{
    g_1de4378 = g_1dfbe80;
    FUN_00349970();
}
