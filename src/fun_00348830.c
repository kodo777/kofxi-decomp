#include "symbols.h"
extern void FUN_00348960(void);
extern void net_startScreenEnter(void *);
extern char g_1dedddc0[];
extern char *g_3d4068;
extern int g_1de42c4, g_1de42c8, g_1de42cc, g_1de42d0, g_1de42d4;
extern void net_stageDrawTask(void);

/* net_categorySelectInit 0x348830, 304 bytes */
/* desc: Parses the category list reply into six slots and enters the category screen. */
void net_categorySelectInit(void)
{
    int i;
    int n;
    int *p;
    int idx;

    p = (int *)g_1dedddc0;
    task_setOrCreate(net_stageDrawTask, 0);
    task_setOrCreate(net_categorySelectDraw, 1);
    clearBuf_1de4380();
    g_1de42c0[0] = -1;
    i = 0;
    n = p[1];
    g_1de42c4 = -1;
    g_1de42c8 = -1;
    g_1de42cc = -1;
    g_1de42d0 = -1;
    g_1de42d4 = -1;
    for (; i < n; i++) {
        idx = *(signed char *)(p + 3) - 0x31;
        *(int *)(g_3d4068 + idx * 0x28) = 1;
        g_1de42c0[idx] = p[0x10];
        *(int *)(g_3d4068 + idx * 0x28 + 4) = p[2];
        FUN_00129f70(g_3d4068 + idx * 0x28 + 8, p + 3);
        p += 0x61;
    }
    net_startScreenEnter(FUN_00348960);
}
