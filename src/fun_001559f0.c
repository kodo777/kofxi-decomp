#include "symbols.h"

extern int *task_getParent(int *p);

/* task_getParentWork 0x1559F0, 32 bytes */
/* desc: Returns the work area of the task's parent. */
int task_getParentWork(int *p)
{
    return task_getParent(p)[4];
}
