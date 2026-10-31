/* NON-MATCHING best attempt: best 90.5%: loop reg alloc only (target keeps n in a1 with tmp v1; ours n in v1, tmp coalesced). Retry 2 also tried: reusing n for cur->next in final block (no change), while(cur!=n){prev=n;n=prev->next;} (worse, loop rotated), goto loop with tmp (same 90.5%). Untried: global typed as Hd*, different struct/array access, -O flags per-unit. */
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
loop:
        if (cur != n) {
            t = n->next;
            prev = n;
            n = t;
            goto loop;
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
