#include "symbols.h"

extern void FUN_001a48c0(int);
extern void task_setOrCreate(void *, int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_344000[];
extern void FUN_00346b70(void);

/* FUN_00346b20 0x346b20, 80 bytes */
void FUN_00346b20(void)
{
    g_1de4378 = 1;
    FUN_001a48c0(0x19);
    task_setOrCreate(D_344000, 1);
    FUN_002099d0(FUN_00346b70);
}
