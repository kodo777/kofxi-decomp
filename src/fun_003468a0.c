#include "symbols.h"

extern void FUN_001a48c0(int);
extern void task_setOrCreate(void *, int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_343FF0[];
extern void FUN_003468f0(void);

/* FUN_003468a0 0x3468A0, 80 bytes */
void FUN_003468a0(void)
{
    FUN_001a48c0(13);
    task_setOrCreate(D_343FF0, 1);
    g_1dfbe90 = 60;
    FUN_002099d0(FUN_003468f0);
}
