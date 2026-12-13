#include "symbols.h"

/* fx_deleteTask 0x164B80, 16 bytes */
/* desc: Wrapper that unlinks and frees an effect task. */
void fx_deleteTask(Task *task)
{
    task_destroy(task);
}
