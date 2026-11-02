#include "symbols.h"

typedef struct TaskB { char pad[8]; void *arg; } TaskB;

extern char s_3ef970[];
extern TaskB *task_create(void *fn, char *name, int a, int b, int c);

/* fun_002099e0 0x2099E0, 96 bytes */
void task_setOrCreate(void *arg, int idx)
{
    TaskB **slot = (TaskB **)&g_1dfbeb0 + idx;
    if (*slot != 0) {
        (*slot)->arg = arg;
    } else {
        *slot = task_create(arg, s_3ef970, 0, 0, 0);
    }
}
