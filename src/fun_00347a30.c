#include "symbols.h"

/* fun_00347a30 0x347A30, 112 bytes */
extern void task_setOrCreate(void *, int);
extern void FUN_00343460(void *);
extern char FUN_003433f0[];
extern char FUN_003477d0[];
extern char FUN_00347aa0[];
extern unsigned short g_1dfbe92;
extern unsigned short g_1dfbe94;
extern char *g_3d4060;

void FUN_00347a30(void)
{
    task_setOrCreate(FUN_003433f0, 0);
    task_setOrCreate(FUN_003477d0, 1);
    g_1dfbe90 = 0;
    g_1dfbe92 = 0;
    g_1dfbe94 = 0;
    FUN_001272d8(g_3d4060 + 0x220, 0xFF, 0x20);
    FUN_00343460(FUN_00347aa0);
}
