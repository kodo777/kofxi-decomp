/* NON-MATCHING best attempt: best 90.5%: loop reg alloc only (target keeps n in a1 with tmp v1; ours n in v1, tmp coalesced). Retry 3 tried: for(n=prev;cur!=n;n=n->next)prev=n (77.1%, rotated loop), while with t=n;n=n->next;prev=t (77.1%, rotated), for(;;){if(cur==n)break;} with block-scoped tmp (90.5%, same as goto). Any while/for-cond form rotates; only goto/for(;;)-break keeps the top-tested shape. Untried: global typed as Hd*, register keyword, -O flags per-unit. Permuter candidate. */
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
