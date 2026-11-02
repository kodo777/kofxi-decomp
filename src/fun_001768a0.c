#include "symbols.h"

typedef struct TaskData { void *self; char pad[0x10]; int arg; char pad2[0xA4]; char b; } TaskData;
typedef struct Task { char pad[0x10]; TaskData *data; } Task;

extern char s_3dd6d8[];
extern void FUN_001763f0(void);
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void FUN_0019f590(void *p, int v, int n);
extern void FUN_001785c0(short v);

/* result_createTask 0x1768A0, 144 bytes */
void result_createTask(int arg, long id)
{
    Task *t = task_create(FUN_001763f0, s_3dd6d8, 0, 0xD8, 0);
    TaskData *d;
    FUN_0019f590(t->data, 0, 0xD8);
    *(Task **)g_9ba240 = t;
    d = t->data;
    d->self = t;
    d->arg = arg;
    d->b = id;
    FUN_001785c0((short)id);
}
