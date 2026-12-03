#include "symbols.h"
extern void FUN_00225ed8(void);
extern int FUN_00225ee8(void);

extern char func_00346050[];
extern char net_connectErrorConfirmLoop[];
extern char D_343FF0[];
extern char g_1de00e0[];
extern char g_1de1158[];
extern char g_1de21d0[];
extern char g_1de3248[];
extern char *g_3d40a0;
extern void net_loadMessageFile(int);
extern void FUN_002099d0(void *);

/* net_loadConfigChainInit 0x346100 */
/* desc: First of a chain of states that feed four buffers in turn to func_00346050 before net_authStart. */
void net_loadConfigChainInit(void)
{
    g_3d40a0 = g_1de00e0;
    scene_setCurrentAndNext((int)func_00346050, (SceneFn)FUN_00346130);
}

void FUN_00346130(void)
{
    g_3d40a0 = g_1de1158;
    scene_setCurrentAndNext((int)func_00346050, (SceneFn)FUN_00346160);
}

void FUN_00346160(void)
{
    g_3d40a0 = g_1de21d0;
    scene_setCurrentAndNext((int)func_00346050, (SceneFn)FUN_00346190);
}

void FUN_00346190(void)
{
    g_3d40a0 = g_1de3248;
    scene_setCurrentAndNext((int)func_00346050, (SceneFn)net_authStart);
}

void FUN_003461c0(void)
{
    int r;
    int *cnt;
    r = FUN_00225ee8();
    FUN_00225ed8();
    cnt = (int *)&g_1dfbe90;
    *cnt = *cnt + 1;
    if (r == 0 && (unsigned)*cnt < 60)
        return;
    switch (r) {
    case -20000:
    case -20001:
        net_loadMessageFile(8);
        break;
    case -20002:
        net_loadMessageFile(60);
        break;
    case -20003:
        net_loadMessageFile(58);
        break;
    case -20004:
        net_loadMessageFile(6);
        break;
    default:
        net_loadMessageFile(8);
        break;
    }
    task_setOrCreate(D_343FF0, 1);
    FUN_002099d0(net_connectErrorConfirmLoop);
}
