#include "symbols.h"
#include "menuctx.h"

extern void task_create(void *fn, char *name, int a, int b, int c);
extern void FUN_00207ca0(void);
extern void FUN_00208100(void);
extern void FUN_00207750(void);
extern void FUN_002083a0(int);
extern char s_3ef820[];

/* FUN_00208290 0x208290, 272 bytes */
void FUN_00208290(int c)
{
    task_initPool();
    if (g_1dde818 == 0) {
        FUN_001a4610(1);
        FUN_001a4950();
    }
    task_initPool();
    g_menuCtx->f0 = 0;
    *((char *)g_menuCtx + 0x68) = 0;
    *((char *)g_menuCtx + 0x62) = 0;
    *((char *)g_menuCtx + 0x64) = 0;
    *(int *)((char *)g_menuCtx + 0x10) = 0;
    *((char *)g_menuCtx + 0x4F0) = 0;
    g_1dde818 = 0;
    task_create(FUN_00207ca0, s_3ef820, 1, 0, c);
    task_create(FUN_00208100, s_3ef820, 0, 0, c);
    task_create(FUN_00207750, s_3ef820, 0, 0, c);
    FUN_00156380((int)FUN_002083a0);
    FUN_002083a0(0);
}
