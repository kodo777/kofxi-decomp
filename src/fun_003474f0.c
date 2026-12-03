#include "symbols.h"

extern int g_1dfbe80;
extern void net_startScreenEnter(void *);
extern void net_stageDrawTask(void);

/* fun_003474f0 0x3474F0, 96 bytes */
/* desc: Restores the saved selection and re-enters the server selection screen. */
void net_serverSelectReturn(void)
{
    g_1de4378 = g_1dfbe80;
    net_destroyPromptTasks();
    task_setOrCreate(net_stageDrawTask, 0);
    task_setOrCreate(net_serverSelectDraw, 1);
    net_startScreenEnter(net_serverSelectLoop);
}
