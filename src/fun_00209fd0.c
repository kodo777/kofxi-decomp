#include "symbols.h"

/* FUN_00209fd0 0x209FD0, 64 bytes */
extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_344000[];

void FUN_00209fd0(void)
{
    net_loadMessageFile(0x20);
    task_setOrCreate(D_344000, 1);
    g_1de4378 = 0;
    FUN_002099d0(FUN_0020a010);
}
