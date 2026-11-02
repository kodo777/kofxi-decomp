#include "symbols.h"

extern void FUN_001a48c0(int);
extern void task_setOrCreate(void *, int);
extern void clearBuf_1de4380(void);
extern void FUN_001a8b30(int);
extern char D_343FF0[];
extern void FUN_003449f0(int);
extern void FUN_00345b20(int);

/* FUN_00344990 0x344990, 96 bytes */
void FUN_00344990(void)
{
    FUN_001a48c0(0x23);
    task_setOrCreate(D_343FF0, 1);
    clearBuf_1de4380();
    g_1de4378 = 0;
    FUN_001a8b30(0x1000);
    FUN_00156350((int)FUN_00345b20, FUN_003449f0);
}
