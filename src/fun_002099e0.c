#include "symbols.h"

extern char s_3ef970[];

/* fun_002099e0 0x2099E0, 96 bytes */
void task_setOrCreate(void *arg, int idx)
{
    Task **slot = (Task **)&g_1dfbeb0 + idx;
    if (*slot != 0) {
        (*slot)->fn = arg;
    } else {
        *slot = task_create(arg, s_3ef970, 0, 0, 0);
    }
}
