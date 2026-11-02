#include "symbols.h"

extern void FUN_001a48c0(int);
extern void task_setOrCreate(void *, int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_343FF0[];
extern void FUN_0034f620(void);

/* FUN_0034f560 0x34F560, 64 bytes */
void FUN_0034f560(void)
{
    g_9bd9c0 = 0;
    FUN_001a48c0(0x1E);
    task_setOrCreate(D_343FF0, 1);
    FUN_002099d0(FUN_0034f620);
}
