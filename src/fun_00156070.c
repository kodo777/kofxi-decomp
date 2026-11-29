#include "symbols.h"

typedef struct HB { struct HB *next; int size; } HB;

/* desc: first-fit allocation from the task work heap; used by task_create */
void *task_allocWork(int n)
{
    int sz;
    HB *nb;
    HB *new_var;
    HB *prev;
    HB *b;

    n = (n + 3) / 4;
    if (n == 0)
        return 0;
    sz = n * 4 + 8;
    b = (prev = (HB *)g_92f7b8);
    while (1) {
        if (sz > b->size)
            goto next;
        if (sz == b->size) {
            b->size = -sz;
            return b + 1;
        }
        if ((unsigned)(sz + 8) > (unsigned)b->size)
            goto next;
        nb = (HB *)((char *)b + sz);
        if (b->next == 0)
            ((HB *)((char *)b + sz))->next = 0;
        else
            ((HB *)((char *)b + sz))->next = b->next;
        if (b != prev)
            b->next = (HB *)((char *)b + sz);
        ((HB *)((char *)b + sz))->size = b->size - sz;
        b->next = nb;
        b->size = -sz;
        new_var = b + 1;
        return new_var;
next:
        if (b->next == 0)
            return 0;
        prev = b;
        b = b->next;
    }
}
