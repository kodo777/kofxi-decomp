#include "symbols.h"

extern unsigned short g_9bda88;
extern void FUN_00155dc0(int a);

/* FUN_0017c040 0x17C040, 96 bytes */
void FUN_0017c040(int a)
{
    g_9bd9d0 = 0xFF;
    task_initPool();
    slots_releaseAll();
    g_9bda88 &= 0xFFFC;
    FUN_00155dc0(a);
}
