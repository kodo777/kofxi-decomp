#include "symbols.h"

typedef struct TaskData { char b0; char b1; char b2; } TaskData;

extern char s_3def48[];

/* file_createMesDataLoadTask 0x19BE10, 96 bytes */
/* desc: Creates the "MES DATA LOAD" task for the given message data index. */
void file_createMesDataLoadTask(char arg)
{
    TaskData *d;
    g_9bd4f8 = 0;
    d = task_create(file_loadMesDataTask, s_3def48, 4, 3, 0)->work;
    d->b1 = 0;
    d->b0 = 0;
    d->b2 = arg;
}
