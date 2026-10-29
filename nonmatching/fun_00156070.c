/* NON-MATCHING best attempt: 98.7%: unchanged after retry: prev gets a4 and sz+8 a0 (target prev=a0, sz+8=v1, size/compare temps v0/at). Retry tried: prev loaded first then b=prev, cached b->size local, separate count var (n not reused), chained b=prev=head, structured for(;;) without goto; all identical 98.7%. Not struct-related. */
#include "symbols.h"

typedef struct HB { struct HB *next; int size; } HB;

void *FUN_00156070(int n)
{
    int sz;
    HB *nb;
    HB *prev;
    HB *b;

    n = (n + 3) / 4;
    if (n == 0)
        return 0;
    sz = n * 4 + 8;
    b = (HB *)g_92f7b8;
    prev = b;
    while (1) {
        if (b->size < sz)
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
        return b + 1;
next:
        if (b->next == 0)
            return 0;
        prev = b;
        b = b->next;
    }
}
