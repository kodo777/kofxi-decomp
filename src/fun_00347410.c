#include "symbols.h"
extern void *FUN_00127120(void *d, const void *s, int n);
extern void FUN_0020d6c0(unsigned short *dst, unsigned short *src);
extern void net_startScreenEnter(void *);
extern char *g_3d4060;
extern char g_1dedddc0[];
extern void net_stageDrawTask(void);

/* net_serverSelectInitFresh 0x347410, 224 bytes */
/* desc: Clears the selection index, copies 5 server name entries from the received buffer, sets up server-select tasks and enters
 * net_serverSelectLoop. */
void net_serverSelectInitFresh(void)
{
    int i;
    char *p;
    int off;

    g_1de4378 = 0;
    p = g_1dedddc0;
    clearBuf_1de4380();
    for (i = 0, off = 0; i < 5; i++) {
        FUN_00127120(g_3d4060 + off, p + 0x104, 32);
        FUN_00127120(g_3d4060 + off + 0x20, p + 0x124, 32);
        FUN_0020d6c0((unsigned short *)(g_3d4060 + off + 0x40), (unsigned short *)(g_3d4060 + off + 0x20));
        p += 0xA4;
        off += 0x60;
    }
    net_destroyPromptTasks();
    task_setOrCreate(net_stageDrawTask, 0);
    task_setOrCreate(net_serverSelectDraw, 1);
    net_startScreenEnter(net_serverSelectLoop);
}
