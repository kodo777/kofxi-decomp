#include "symbols.h"

extern void task_setOrCreate(void *, int);
extern void FUN_00343460(void (*fn)(void));
extern void FUN_0034b350(void);
extern void FUN_0034b420(void);

/* FUN_0034b3e0 0x34B3E0, 64 bytes */
void FUN_0034b3e0(void)
{
    g_1de4378 = 0;
    task_setOrCreate(FUN_0034b350, 1);
    FUN_00343460(FUN_0034b420);
}
