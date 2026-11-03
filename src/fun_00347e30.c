#include "symbols.h"

extern int g_1dfbe80;
extern void FUN_001a48c0(int, int, int);
extern void task_setOrCreate(void *, int);
extern void FUN_002099d0(void (*fn)(void));
extern char FUN_003433f0[];
extern char D_344000[];
extern void FUN_00347ea0(void);

/* FUN_00347e30 0x347E30, 112 bytes */
void FUN_00347e30(void)
{
    int v = g_1de4378;
    g_1dfbe80 = v;
    g_1de4378 = 1;
    FUN_001a48c0(0x18, 1, v);
    task_setOrCreate(FUN_003433f0, 0);
    task_setOrCreate(D_344000, 1);
    FUN_002099d0(FUN_00347ea0);
}
