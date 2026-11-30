#include "symbols.h"
extern void FUN_00207750(void);
#include "menuctx.h"
extern char s_3ef820[];

/* FUN_00208290 0x208290, 272 bytes */
void FUN_00208290(int c)
{
    task_initPool();
    if (g_1dde818 == 0) {
        sys_setMemoryLayout(1);
        menu_loadCsetData();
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
    scene_setCurrent((int)FUN_002083a0);
    FUN_002083a0(0);
}
