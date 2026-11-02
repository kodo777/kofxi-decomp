#include "symbols.h"

extern int g_1dfbe88;
extern void task_setOrCreate(void *, int);
extern void FUN_00343460(void (*fn)(void));
extern void FUN_003491b0(void);
extern void FUN_00349280(void);

/* FUN_00349240 0x349240, 64 bytes */
void FUN_00349240(void)
{
    g_1de4378 = g_1dfbe88;
    task_setOrCreate(FUN_003491b0, 1);
    FUN_00343460(FUN_00349280);
}
