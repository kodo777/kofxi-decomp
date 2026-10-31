/* NON-MATCHING best attempt: best 90.5%: free-list coalesce; loop only differs in reg alloc (target keeps n in a1 with separate tmp v1, ours uses v1 for n and drops tmp); tried while/for/for(;;)+break, tmp t, decl order, chained init */
#include "symbols.h"

typedef struct Hd { struct Hd *next; int size; } Hd;

/* FUN_00156140 0x156140, 192 bytes */
void FUN_00156140(Hd *cur)
{
    Hd *t, *prev, *n;
    if (cur != 0) {
        cur = cur - 1;
        prev = (Hd *)g_92f7b8;
        n = prev;
        for (;;) {
            if (cur == n) break;
            t = n->next;
            prev = n;
            n = t;
        }
        if (cur->size < 0) {
            cur->size = -cur->size;
        }
        if ((char *)prev + prev->size == (char *)cur && prev->size > 0) {
            prev->next = cur->next;
            prev->size = prev->size + cur->size;
            cur = prev;
        }
        if ((char *)cur + cur->size == (char *)cur->next && cur->next->size > 0) {
            cur->size = cur->size + cur->next->size;
            cur->next = cur->next->next;
        }
    }
}
