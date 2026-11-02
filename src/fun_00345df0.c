#include "symbols.h"

extern void FUN_001a48c0(int);
extern void task_setOrCreate(void *, int);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_003433f0(void);
extern char D_343FF0[];
extern void FUN_00345e50(void);

/* FUN_00345df0 0x345DF0 */
void FUN_00345df0(void)
{
    FUN_00221a58(g_3d40a8);
}

/* FUN_00345e00 0x345E00 */
void FUN_00345e00(void)
{
    FUN_001a48c0(0x12);
    task_setOrCreate((void *)FUN_003433f0, 0);
    task_setOrCreate(D_343FF0, 1);
    FUN_002099d0(FUN_00345e50);
}
