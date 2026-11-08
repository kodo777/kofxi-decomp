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
} Task;
extern struct Task *g_9affd4[];
void FUN_00156140(void *p);
void FUN_00156040(Task *t);
void FUN_001a0560(void);

/* FUN_00155ca0 0x155CA0, 256 bytes: unlink task from per-id list */
void FUN_00155ca0(Task *t)
{
    Task *head;
    Task *tail;
    Task **pHead;
    Task **pTail;
    if (t->f20 != -1) {
        pHead = &g_9affd0[t->id][0];
        pTail = &g_9affd4[t->id * 2];
        head = *pHead;
        tail = *pTail;
        if (t->buf != 0)
            FUN_00156140(t->buf);
        if (head == tail) {
            head = 0;
            tail = 0;
        } else if (t == head) {
            head = t->link14;
            head->link18 = 0;
        } else if (t == tail) {
            tail = t->link18;
            tail->link14 = 0;
        } else {
            t->link18->link14 = t->link14;
            t->link14->link18 = t->link18;
        }
        t->f20 = -1;
        *pHead = head;
        *pTail = tail;
        FUN_00156040(t);
        return;
    }
    FUN_001a0560();
}
