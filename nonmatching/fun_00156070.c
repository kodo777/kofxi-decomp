/* NON-MATCHING best attempt: 99.8% (was 98.7%) via permuter score-10 candidate: b = (prev = head); sz > b->size; new_var = b + 1 before the last return; only sltu at,v0,v1 / bnez at vs v0 left at the unsigned size compare (4 compare spellings tried) */
#include "symbols.h"

typedef struct HB { struct HB *next; int size; } HB;

void *FUN_00156070(int n)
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
        if ((unsigned)b->size < (unsigned)(sz + 8))
            goto next;
        nb = (HB *)((char *)b + sz);
        if (b->next == 0)
            nb->next = 0;
        else
            nb->next = b->next;
        if (b != prev)
            b->next = nb;
        nb->size = b->size - sz;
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
