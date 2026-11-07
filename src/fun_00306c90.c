#include "symbols.h"

extern void FUN_00301ae0(int, int);
extern void FUN_003059e0(void *a);
extern void FUN_00305a00(void);
extern void FUN_00305df0(void);
extern void FUN_003061f0(void);
extern void FUN_00306830(void);

/* FUN_00306c90 0x306C90, 192 bytes */
void FUN_00306c90(void)
{
    FUN_00301ae0(0, 9);
    g_1dde818 = 0;
    switch (g_gameMode) {
    case 14:
        FUN_003059e0((void *)FUN_00305a00);
        break;
    case 1:
    case 3:
    case 5:
        FUN_003059e0((void *)FUN_00306830);
        break;
    case 7:
        FUN_003059e0((void *)FUN_003061f0);
        break;
    default:
        FUN_003059e0((void *)FUN_00305df0);
        break;
    }
}
