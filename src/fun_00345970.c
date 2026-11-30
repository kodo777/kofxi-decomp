#include "symbols.h"
extern void FUN_001a8968(char *);

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void net_loadMessageFile(int);
extern char D_343FF0[];
extern char s_4050a0[];
extern void net_netcnfPromptInit(void);
void FUN_002099d0(SceneFn fn);

/* D_345970 0x345970, 208 bytes */
void D_345970(void)
{
    int a;
    int b;
    int c;

    FUN_0011ee38(0, 0, &a, 0, &b);
    FUN_0011ed18(0, 0, &c);
    if (a != 2 || c == -1) {
        net_loadMessageFile(0x39);
        task_setOrCreate(D_343FF0, 1);
        scene_setCurrentAndNext((int)net_netcnfConfirmWaitLoop, (SceneFn)net_netcnfPromptInit);
    } else {
        net_loadMessageFile(0x32);
        task_setOrCreate(D_343FF0, 1);
        FUN_001a8968(s_4050a0);
        FUN_002099d0((SceneFn)net_netcnfDeleteWaitLoop);
    }
}
