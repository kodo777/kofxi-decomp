#include "symbols.h"

/* opt_propagation off around the function (found by scripts/optsweep.py --parked, 2026-11-25): without it 6 words differ */
#pragma push
#pragma opt_propagation off

typedef struct Hd { struct Hd *next; int size; } Hd;

/* task_freeWork 0x156140, 192 bytes */
/* desc: frees a task work block and merges it with its neighbours */
void task_freeWork(Hd *cur)
{
    Hd *t, *prev, *n;
    if (cur != 0) {
        cur = cur - 1;
        prev = (Hd *)g_92f7b8;
        n = prev;
        for (;;) {
            Hd *nx;
            if (cur == n) break;
            nx = n->next;
            prev = n;
            n = nx;
        }
        if (cur->size < 0) {
            cur->size = -cur->size;
        }
        if ((char *)prev + prev->size == (char *)cur && prev->size > 0) {
            prev->next = cur->next;
            prev->size = prev->size + cur->size;
            cur = prev;
        }
        n = cur->next;
        if ((char *)cur + cur->size == (char *)n && n->size > 0) {
            cur->size = cur->size + n->size;
            cur->next = cur->next->next;
        }
    }
}
#pragma pop
