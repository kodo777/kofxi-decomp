#include "symbols.h"

extern int g_1ddfe50;
extern char D_344000[];
extern char D_34D820[];
extern char D_34D910[];
extern void FUN_002099d0(void *);
extern void net_loadMessageFile(int);

/* FUN_0034d7b0 0x34D7B0, 112 bytes */
void FUN_0034d7b0(void)
{
    if (g_1ddfe50 < 3) {
        FUN_002099d0(D_34D910);
    } else {
        g_1de4378 = 1;
        net_loadMessageFile(0x21);
        task_setOrCreate(D_344000, 1);
        FUN_002099d0(D_34D820);
    }
}
