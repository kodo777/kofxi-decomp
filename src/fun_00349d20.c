#include "symbols.h"

extern int g_1dfbe80;
extern short g_1dfbe96;
extern void FUN_001a48c0(int, int);
extern void task_setOrCreate(void *, int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_344000[];
extern void FUN_00349d80(void);

/* FUN_00349d20 0x349D20, 96 bytes */
void FUN_00349d20(void)
{
    int v = g_1dfbe80;
    g_1de4378 = v;
    g_1dfbe96 = v;
    FUN_001a48c0(0x1B, v);
    g_1de4378 = 1;
    task_setOrCreate(D_344000, 1);
    FUN_002099d0(FUN_00349d80);
}
