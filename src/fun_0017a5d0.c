#include "symbols.h"

typedef struct { int v[8]; } Ent32;

/* result_startClear 0x17A5D0, 128 bytes */
/* desc: Resets the task pool, work words and slots, then creates the demo clear task. */
void result_startClear(void)
{
    int i;
    int j;
    Ent32 *p;

    g_9bd9d0 = 0xFF;
    g_9ba344 = 0;
    task_initPool();
    p = (Ent32 *)g_9ba240;
    for (i = 0; i < 80; i += 8) {
        for (j = 0; j < 8; j++)
            p->v[j] = 0;
        p++;
    }
    slots_releaseAll();
    result_createClearTask();
}
