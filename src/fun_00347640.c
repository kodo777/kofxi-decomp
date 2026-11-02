#include "symbols.h"

extern void FUN_001a48c0(int);
extern void task_setOrCreate(void *, int);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_003433f0(void);
extern char D_343FF0[];
extern void FUN_00347690(void);

/* FUN_00347640 0x347640, 80 bytes */
void FUN_00347640(void)
{
    FUN_001a48c0(0x1c);
    task_setOrCreate((void *)FUN_003433f0, 0);
    task_setOrCreate(D_343FF0, 1);
    FUN_002099d0(FUN_00347690);
}
