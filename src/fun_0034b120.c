#include "symbols.h"

extern void FUN_001a48c0(int);
extern void task_setOrCreate(void *, int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_344000[];
extern void FUN_0034b170(void);

/* FUN_0034b120 0x34B120, 80 bytes */
void FUN_0034b120(void)
{
    g_1de4378 = 1;
    FUN_001a48c0(70);
    task_setOrCreate(D_344000, 1);
    FUN_002099d0(FUN_0034b170);
}
