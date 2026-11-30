#include "symbols.h"

extern void net_loadMessageFile(int a);
extern void FUN_002099d0(void (*fn)(void));
extern char D_343FF0[];

/* net_categoryEnterFailConfirmInit 0x34B090, 64 bytes */
/* desc: Loads message 45, creates the dialog task and installs net_categoryEnterFailConfirmLoop. */
void net_categoryEnterFailConfirmInit(void)
{
    net_loadMessageFile(45);
    task_setOrCreate((void (*)(void))D_343FF0, 1);
    FUN_002099d0(net_categoryEnterFailConfirmLoop);
}
