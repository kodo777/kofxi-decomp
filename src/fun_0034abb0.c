#include "symbols.h"

void task_setOrCreate(void (*fn)(void), int a);
void FUN_00343460(void (*fn)(void));
void FUN_0034a2a0(void);
void FUN_0034abe0(void);

/* FUN_0034abb0 0x34ABB0, 48 bytes */
void FUN_0034abb0(void)
{
    task_setOrCreate(FUN_0034a2a0, 1);
    FUN_00343460(FUN_0034abe0);
}
