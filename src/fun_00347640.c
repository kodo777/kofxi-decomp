#include "symbols.h"

extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern void net_stageDrawTask(void);
extern char D_343FF0[];

/* net_serverEntryFailConfirmInit 0x347640, 80 bytes */
/* desc: Shows message 0x1c after reply 0x4221 and waits in net_serverEntryFailConfirmLoop. */
void net_serverEntryFailConfirmInit(void)
{
    net_loadMessageFile(0x1c);
    task_setOrCreate((void *)net_stageDrawTask, 0);
    task_setOrCreate(D_343FF0, 1);
    FUN_002099d0(net_serverEntryFailConfirmLoop);
}
