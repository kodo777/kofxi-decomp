#include "symbols.h"

extern void FUN_003076d0(void);
extern void FUN_00307870(int a);
extern void scene_ReturnToTitle(int);
void func_003079C0(int a);

/* FUN_003079b0 0x3079B0, 80 bytes (stub + func_003079C0 at 0x3079C0) */
void FUN_003079b0(void)
{
    FUN_003076d0();
}

void func_003079C0(int a)
{
    FUN_00307870(a);
    g_9e9728 = 0;
    scene_change(scene_ReturnToTitle, a);
}
