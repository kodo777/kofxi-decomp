#include "symbols.h"
extern void FUN_00127120(void *, void *, int);
extern void FUN_0020d6c0(void *, void *);
extern void net_startScreenEnter(void *);
extern void net_stageDrawTask(void);
extern int g_1dfbe80;
extern char *g_3d4060;
extern char g_1dedddc0[];

/* net_serverSelectInitKeepSel 0x347550, 240 bytes */
/* desc: Same as the server-select init but keeps the previous selection from g_1dfbe80 instead of resetting it. */
void net_serverSelectInitKeepSel(void)
{
    int i;
    char *p;
    int off;

    g_1de4378 = g_1dfbe80;
    p = g_1dedddc0;
    clearBuf_1de4380();
    for (i = 0, off = 0; i < 5; i++) {
        FUN_00127120(g_3d4060 + off, p + 0x104, 0x20);
        FUN_00127120(g_3d4060 + off + 0x20, p + 0x124, 0x20);
        FUN_0020d6c0(g_3d4060 + off + 0x40, g_3d4060 + off + 0x20);
        p += 0xa4;
        off += 0x60;
    }
    net_destroyPromptTasks();
    task_setOrCreate(net_stageDrawTask, 0);
    task_setOrCreate(net_serverSelectDraw, 1);
    net_startScreenEnter(net_serverSelectLoop);
}
