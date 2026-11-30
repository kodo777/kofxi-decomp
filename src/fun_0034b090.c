#include "symbols.h"

extern void net_loadMessageFile(int a);
extern void FUN_002099d0(void (*fn)(void));
extern char D_343FF0[];

/* FUN_0034b090 0x34B090, 64 bytes */
void FUN_0034b090(void)
{
    net_loadMessageFile(45);
    task_setOrCreate((void (*)(void))D_343FF0, 1);
    FUN_002099d0(net_categoryEnterFailConfirmLoop);
}
