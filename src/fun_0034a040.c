#include "symbols.h"

extern int g_1dfbe80;

/* fun_0034a040 0x34A040, 112 bytes */
/* desc: Destroys the task stored in slot idx of a task-handle array and clears it. */
void net_destroyTaskSlot(int idx)
{
    int *p = &g_1dfbeb0 + idx;

    if (*p != 0) {
        task_destroy((void *)*p);
        *p = 0;
    }
}

/* desc: Restores the saved slot cursor and re-enters the name list. */
void net_listSelectRestoreCursor(void)
{
    g_1de4378 = g_1dfbe80;
    FUN_00349970();
}
