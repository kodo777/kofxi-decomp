#include "symbols.h"

extern int g_1dfbe80;
extern void FUN_00300f30(void);
extern void task_setOrCreate(void *, int);
extern void FUN_00343460(void *);
extern void FUN_003433f0(void);
extern void FUN_003483b0(void);
extern void FUN_003480e0(void);

/* fun_003474f0 0x3474F0, 96 bytes */
void FUN_003474f0(void)
{
    g_1de4378 = g_1dfbe80;
    FUN_00300f30();
    task_setOrCreate(FUN_003433f0, 0);
    task_setOrCreate(FUN_003483b0, 1);
    FUN_00343460(FUN_003480e0);
}
