#include "symbols.h"

extern int g_1dfbe80;
extern unsigned short g_1dfbe92;
extern void clearBuf_1de4380(void);
extern void task_setOrCreate(void *, int);
extern void FUN_00343460(void (*fn)(void));
extern void FUN_0034a2a0(void);
extern void FUN_0034a990(void);

/* FUN_0034a940 0x34A940, 80 bytes */
void FUN_0034a940(void)
{
    g_1dfbe90 = 0;
    g_1dfbe92 = 0;
    g_1dfbe80 = 0;
    clearBuf_1de4380();
    task_setOrCreate(FUN_0034a2a0, 1);
    FUN_00343460(FUN_0034a990);
}
