#include "symbols.h"

typedef struct TaskData { char b0; char b1; char b2; } TaskData;
typedef struct Task { char pad[0x10]; TaskData *data; } Task;

extern char s_3def48[];
extern void FUN_0019be70(void);
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);

/* FUN_0019be10 0x19BE10, 96 bytes */
void FUN_0019be10(char arg)
{
    TaskData *d;
    g_9bd4f8 = 0;
    d = task_create(FUN_0019be70, s_3def48, 4, 3, 0)->data;
    d->b1 = 0;
    d->b0 = 0;
    d->b2 = arg;
}
