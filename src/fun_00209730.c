#include "symbols.h"

extern void FUN_00331180(void);
extern void FUN_00331760(void);
extern char s_3ef820[];
extern void task_create(void (*fn)(void), char *name, int a, int b, int c);

/* fun_00209730 0x209730, 112 bytes */
void FUN_00209730(void)
{
    task_initPool();
    g_1dde818 = 0;
    g_1dde800 = 4;
    g_1dde7f8 = 0;
    g_1dde820 = 1;
    FUN_00156380((int)FUN_00331760);
    task_create(FUN_00331180, s_3ef820, 0, 0x34, 0);
}
