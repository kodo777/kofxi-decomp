#include "symbols.h"

extern int g_1dfbe80;
extern void net_startScreenEnter(void *);
extern void FUN_003433f0(void);

/* fun_003474f0 0x3474F0, 96 bytes */
void FUN_003474f0(void)
{
    g_1de4378 = g_1dfbe80;
    net_destroyPromptTasks();
    task_setOrCreate(FUN_003433f0, 0);
    task_setOrCreate(FUN_003483b0, 1);
    net_startScreenEnter(net_serverSelectLoop);
}
