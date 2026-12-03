#include "symbols.h"
extern void FUN_0021eda0(void);
extern void FUN_00224050(void *p);
extern void FUN_002eccb0(void);
extern void FUN_0010f948(char *s, int a);
extern int FUN_0020f2a8(void *p);
extern char g_4051a0[];
extern char g_1de00e0[];
extern char g_1de1158[];
extern char g_1de21d0[];
extern char g_1de3248[];
extern char g_1ddff88[];
extern int g_3d4420;
extern int g_3d40a0;
extern int g_1ddead0;
extern int g_9e9598;
extern unsigned int g_9e9590;
extern void net_stageDrawTask(void);
extern void FUN_003461c0(int);
extern void FUN_00346610(int);
extern void net_linkDownErrorInit(int);

/* net_abortSession 0x346C60, 688 bytes */
/* desc: Resets the screen and tasks, then tears down the network session according to the reason code. */
void net_abortSession(int arg)
{
    g_9e9478 = 1;
    FUN_00154700();
    g_1dfbdc8 = 0;
    net_destroyPromptTasks();
    g_9e9738 = 0;
    task_initPool();
    g_1dfbeb0 = 0;
    g_1dfbeb4 = 0;
    g_1dfbeb8 = 0;
    gfx_setFadeColors(0, 0, 0);
    net_abortCleanupStub();
    slots_releaseAll();
    slots_resetGlobals();
    sys_setMemoryLayout(0);
    net_resetLinkCheck();
    net_loadBbmMenuData();
    g_9bd9c0 = 0;
    task_setOrCreate(net_stageDrawTask, 0);
    FUN_0010f948(g_4051a0, arg);
    if (arg == 0) {
        FUN_00224050(g_1de00e0);
        FUN_00224050(g_1de1158);
        FUN_00224050(g_1de21d0);
        FUN_00224050(g_1de3248);
        *(int *)&g_1dfbe90 = 0;
        scene_setCurrentAndNext((int)net_errorStartTask, FUN_003461c0);
    } else if (arg == 1) {
        FUN_00224050(g_1de00e0);
        FUN_00224050(g_1de1158);
        FUN_00224050(g_1de21d0);
        FUN_00224050(g_1de3248);
        *(int *)&g_1dfbe90 = 0;
        scene_setCurrentAndNext((int)net_errorStartTask, FUN_003461c0);
    } else if (arg == 9) {
        FUN_0021eda0();
        FUN_002eccb0();
        g_1dfbe90 = arg;
        if (net_isInterfaceUp() == 0) {
            if (g_9e9598 != 0) {
                g_9e9598 -= 1;
            }
            if (g_9e9590 < 10) {
                g_9e9590 += 1;
            }
            scene_setCurrentAndNext((int)net_errorStartTask, net_linkDownErrorInit);
            return;
        }
        if (FUN_0020f2a8(g_1ddff88) > 0) {
            g_1ddeab8 = (int)g_1ddff88;
            g_1ddead0 = (int)&g_3d4420;
            g_3d40a0 = (int)g_1de21d0;
            scene_setCurrentAndNext((int)net_closeSessionLoop, net_linkDownErrorInit);
        } else {
            scene_setCurrentAndNext((int)net_errorStartTask, net_linkDownErrorInit);
        }
        return;
    } else {
        FUN_0021eda0();
        g_1dfbe90 = arg;
        scene_setCurrentAndNext((int)net_errorStartTask, FUN_00346610);
    }
}
