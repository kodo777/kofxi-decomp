#include "symbols.h"

/* fun_00300f30 0x300F30, 96 bytes */
/* desc: Destroys and clears the three task handles held in the global task array. */
void net_destroyPromptTasks(void)
{
    int i;
    int *p = &g_1dfbeb0;

    for (i = 0; i < 3; i++, p++) {
        if (*p != 0) {
            task_destroy((void *)*p);
            *p = 0;
        }
    }
}
