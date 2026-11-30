#include "symbols.h"

extern int g_1dfbe80;
extern void net_loadMessageFile(int, int, int);
extern void FUN_002099d0(void (*fn)(void));
extern char FUN_003433f0[];
extern char D_344000[];

/* FUN_00347fb0 0x347FB0, 112 bytes */
void FUN_00347fb0(void)
{
    int v = g_1de4378;
    g_1dfbe80 = v;
    g_1de4378 = 1;
    net_loadMessageFile(0x19, 1, v);
    task_setOrCreate(FUN_003433f0, 0);
    task_setOrCreate(D_344000, 1);
    FUN_002099d0(net_serverSelectQuitConfirmLoop);
}
