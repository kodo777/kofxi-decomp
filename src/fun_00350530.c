#include "symbols.h"

extern void FUN_00301fd0(int, int);
extern void FUN_00301ae0(int, int);
extern void FUN_00301890(void);
extern void FUN_00350360(int);

/* FUN_00350530 0x350530, 144 bytes */
void FUN_00350530(void)
{
    unsigned char t;
    g_9e9738 = 0;
    task_initPool();
    g_1dfbeb0 = 0;
    g_1dfbeb4 = 0;
    g_1dfbeb8 = 0;
    slots_releaseAll();
    slots_resetGlobals();
    t = g_9bdae0;
    g_9bdae0 = t | 2;
    g_gameMode = 14;
    FUN_00301fd0(14, t);
    FUN_00301ae0(0, 9);
    FUN_00301890();
    FUN_00350360(0);
}
