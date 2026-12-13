#include "symbols.h"

extern struct Task *g_9affd4[];
void task_freeWork(void *p);
void task_pushFreeSlot(Task *t);
void FUN_001a0560(void);

/* task_destroy 0x155CA0, 256 bytes: unlink task from per-id list */
/* desc: Unlinks a task from its priority list, frees its work and returns it to the free slots. */
void task_destroy(void *task)   /* (void *: every task function passes its own work-typed pointer) */
{
    Task *t = task;
    Task *head;
    Task *tail;
    Task **pHead;
    Task **pTail;
    if (t->age != -1) {
        pHead = &g_9affd0[t->prio][0];
        pTail = &g_9affd4[t->prio * 2];
        head = *pHead;
        tail = *pTail;
        if (t->work != 0)
            task_freeWork(t->work);
        if (head == tail) {
            head = 0;
            tail = 0;
        } else if (t == head) {
            head = t->next;
            head->prev = 0;
        } else if (t == tail) {
            tail = t->prev;
            tail->next = 0;
        } else {
            t->prev->next = t->next;
            t->next->prev = t->prev;
        }
        t->age = -1;
        *pHead = head;
        *pTail = tail;
        task_pushFreeSlot(t);
        return;
    }
    FUN_001a0560();
}
