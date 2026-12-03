#include "symbols.h"

extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_343FF0[];

/* net_linkDownErrorInit 0x3468A0, 80 bytes */
/* desc: Shows error message 13 after an abort with reason 9, arms a delay and waits for confirm. */
void net_linkDownErrorInit(void)
{
    net_loadMessageFile(13);
    task_setOrCreate(D_343FF0, 1);
    g_1dfbe90 = 60;
    FUN_002099d0(net_linkDownErrorConfirmLoop);
}
