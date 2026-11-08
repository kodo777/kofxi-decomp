#include "symbols.h"
#include "menuctx.h"

extern void task_create(void *fn, char *name, int a, int b, int c);
extern void FUN_002041a0(void);
extern void FUN_00203940(int a, int b, int c);
extern void FUN_00203ea0(int a);
extern void FUN_002066a0(void);
extern void FUN_00207c70(void);
extern void FUN_00206530(void);
extern void FUN_002064e0(void);
extern void FUN_00208770(void);
extern unsigned char D_3998A0[];
extern char s_3ef820[];

/* FUN_00208660 0x208660, 272 bytes */
void FUN_00208660(int c)
{
    FUN_002041a0();
    FUN_00203940(0xB0, 0x186, 1);
    task_create(FUN_002066a0, s_3ef820, 0, 0, c);
    task_create(FUN_00207c70, s_3ef820, 0, 0, c);
    task_create(FUN_00206530, s_3ef820, 0, 0, c);
    task_create(FUN_002064e0, s_3ef820, 0, 0, c);
    g_1dde818 = 1;
    {
        MenuCtx *m = g_menuCtx;
        if (m->f0 > 0x2F) {
            m->f0 = 0;
        }
    }
    FUN_00203ea0(D_3998A0[g_menuCtx->f0]);
    FUN_00156380((int)FUN_00208770);
}
