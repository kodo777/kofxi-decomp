#include "symbols.h"

void FUN_0020a330(int a);
void FUN_00209e80(int a);
void FUN_00225ef8(int a);
int  FUN_003430a0(void);
void FUN_001a48c0(int a);
void FUN_001a47c0(int a);
void task_setOrCreate(void *fn, int a);
void FUN_00209830(int a);
void FUN_00209840(int a);
void FUN_00209f00(int a);
void FUN_002099d0(void *fn);
extern unsigned short g_1dfbe90;
extern short g_1dfbe92;

/* FUN_00209e60 0x209E60, 160 bytes */
void FUN_00209e60(void)
{
    FUN_00156350((int)FUN_0020a330, (SceneFn)FUN_00209e80);
}

void FUN_00209e80(int a)
{
    FUN_00225ef8(0);
    if (FUN_003430a0() == 0) {
        FUN_001a48c0(59);
        task_setOrCreate(FUN_00209830, 1);
    } else {
        FUN_001a47c0(g_1dfbe90);
        task_setOrCreate(FUN_00209840, 1);
    }
    g_1dfbe92 = 30;
    FUN_002099d0(FUN_00209f00);
}
