#include "symbols.h"

extern void FUN_001a48c0(int);
extern void FUN_002099d0(void (*fn)(void));
extern void task_setOrCreate(void *, int);
extern void D_344000(void);
extern void D_345850(void);
extern void D_345970(void);
extern void FUN_00345ae0(void);
extern void *g_1dfbe80;
extern void *g_1dfbe84;

/* fun_003457e0 0x3457E0, 112 bytes */
void FUN_003457e0(void)
{
    FUN_001a48c0(g_1dfbe90);
    task_setOrCreate(D_344000, 1);
    g_1de4378 = 1;
    g_1dfbe80 = D_345970;
    g_1dfbe84 = FUN_00345ae0;
    FUN_002099d0(D_345850);
}
