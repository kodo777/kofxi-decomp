#include "symbols.h"

extern int g_1dfbe80;
extern short g_1dfbe96;
extern void net_loadMessageFile(int, int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_344000[];

/* net_listNameConfirmInit 0x349D20, 96 bytes */
/* desc: Loads message 0x1B, creates the dialog task and installs net_listNameConfirmLoop. */
void net_listNameConfirmInit(void)
{
    int v = g_1dfbe80;
    g_1de4378 = v;
    g_1dfbe96 = v;
    net_loadMessageFile(0x1B, v);
    g_1de4378 = 1;
    task_setOrCreate(D_344000, 1);
    FUN_002099d0(net_listNameConfirmLoop);
}
