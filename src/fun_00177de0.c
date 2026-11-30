#include "symbols.h"

typedef struct {
    short a;
    short b;
    char  c;
} TaskData;


extern char s_3de688[];

/* result_createClearTask 0x177DE0, 80 bytes */
/* desc: Creates the DMO_CLEAR_TASK that tears down the demo data and marks the clear state as started. */
void result_createClearTask(void)
{
    TaskData *d = task_create(result_clearTask, s_3de688, 250, 6, 0)->work;
    d->b = 0;
    d->c = 1;
    d->a = 0;
    g_9bace8 = 1;
}
