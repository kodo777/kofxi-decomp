#include "symbols.h"

extern void FUN_001a48c0(int);
extern void task_setOrCreate(void *, int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_343FF0[];
extern void FUN_0034f620(void);

/* FUN_0034f5e0 0x34F5E0, 64 bytes */
void FUN_0034f5e0(void)
{
    g_9bd9c0 = 0;
    FUN_001a48c0(0x1F);
    task_setOrCreate(D_343FF0, 1);
    FUN_002099d0(FUN_0034f620);
}
