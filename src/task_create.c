#include "symbols.h"

Task *task_popFreeSlot(void);
void task_pushFreeSlot(Task *t);

Task *task_create(void *fn, char *name, int prio, int size, int arg)
{
    Task *t;
    Task *head;
    Task *tail;
    void *buf;
    if (prio >= 256)
        return 0;
    if ((t = task_popFreeSlot()) == 0)
        return 0;
    if (size != 0) {
        if ((buf = task_allocWork(size)) == 0) {
            task_pushFreeSlot(t);
            return 0;
        }
        FUN_0019f590(buf, 0, size);
    } else {
        buf = 0;
    }
    head = g_9affd0[prio][0];
    tail = g_9affd0[prio][1];
    t->f00 = 0;
    t->fn = fn;
    t->f0c = 0;
    t->work = buf;
    t->arg = arg;
    t->prio = prio;
    t->age = 0;
    FUN_0012a598(t->name, name, 15);
    t->name[15] = 0;
    if (head == 0) {
        t->next = 0;
        head = t;
        t->prev = 0;
    } else {
        t->next = 0;
        t->prev = tail;
        tail->next = t;
    }
    g_9affd0[prio][0] = head;
    g_9affd0[prio][1] = t;
    return t;
}
