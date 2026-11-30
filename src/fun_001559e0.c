#include "symbols.h"

/* task_getParent 0x1559E0, 16 bytes */
/* desc: Returns the task's creation argument, which callers use as the parent task. */
int task_getParent(int *p)
{
    return p[7];
}
