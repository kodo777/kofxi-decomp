#include "symbols.h"

extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_343FF0[];

/* FUN_00346930 0x346930, 64 bytes */
void FUN_00346930(void)
{
    net_loadMessageFile(0x49);
    task_setOrCreate(D_343FF0, 1);
    FUN_002099d0(net_errorLeaveConfirmLoop);
}
