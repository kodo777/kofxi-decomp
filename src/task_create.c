#include "symbols.h"

typedef struct Task {
    int a0;
    int id;
    int fn;
    int f0c;
    void *buf;
    struct Task *link14;
    struct Task *link18;
    int f1c;
    short f20;
    char name[15];
    char pad31[0x34 - 0x31 - 1];
} Task;
Task *FUN_00156000(void);
void FUN_00156040(Task *t);
void *FUN_00156070(int n);
void *FUN_0019f590(void *dst, int v, int n);

Task *task_create(int fn, char *name, int id, int bufSize, int arg)
{
    Task *t;
    Task *head;
    Task *tail;
    void *buf;
    if (id >= 256)
        return 0;
    if ((t = FUN_00156000()) == 0)
        return 0;
    if (bufSize != 0) {
        if ((buf = FUN_00156070(bufSize)) == 0) {
            FUN_00156040(t);
            return 0;
        }
        FUN_0019f590(buf, 0, bufSize);
    } else {
        buf = 0;
    }
    head = g_9affd0[id][0];
    tail = g_9affd0[id][1];
    t->a0 = 0;
    t->fn = fn;
    t->f0c = 0;
    t->buf = buf;
    t->f1c = arg;
    t->id = id;
    t->f20 = 0;
    FUN_0012a598((char *)t + 0x22, name, 15);
    ((char *)t)[0x31] = 0;
    if (head == 0) {
        t->link14 = 0;
        head = t;
        t->link18 = 0;
    } else {
        t->link14 = 0;
        t->link18 = tail;
        tail->link14 = t;
    }
    g_9affd0[id][0] = head;
    g_9affd0[id][1] = t;
    return t;
}
