#include "symbols.h"

typedef struct TaskData { char b0; char b1; char b2; } TaskData;

extern char s_3def48[];
extern void FUN_0019be70(void);

/* FUN_0019be10 0x19BE10, 96 bytes */
void FUN_0019be10(char arg)
{
    TaskData *d;
    g_9bd4f8 = 0;
    d = task_create(FUN_0019be70, s_3def48, 4, 3, 0)->work;
    d->b1 = 0;
    d->b0 = 0;
    d->b2 = arg;
}
