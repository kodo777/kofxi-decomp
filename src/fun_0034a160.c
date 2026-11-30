#include "symbols.h"

extern short g_1dfbe96;
extern void net_loadMessageFile(int, int, int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_344000[];

/* FUN_0034a160 0x34A160, 96 bytes */
void FUN_0034a160(void)
{
    int v = g_1de4378;
    g_1dfbe96 = v;
    g_1de4378 = 1;
    net_loadMessageFile(0x44, 1, v);
    task_setOrCreate(D_344000, 1);
    FUN_002099d0(net_listDeleteConfirmLoop);
}
