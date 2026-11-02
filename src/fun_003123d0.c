#include "symbols.h"

extern void FUN_001a4810(int);
extern void task_setOrCreate(void (*fn)(void), int a);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00312360(void);
extern void FUN_00312410(void);

/* FUN_003123d0 0x3123D0, 64 bytes */
void FUN_003123d0(void)
{
    FUN_001a4810(1);
    task_setOrCreate(FUN_00312360, 1);
    FUN_002099d0(FUN_00312410);
}
