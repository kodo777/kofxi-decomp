#include "symbols.h"

typedef struct N { int pad0; struct N *next; int *val; } N;

/* stage_applyAlphaAnims 0x30D2B0, 80 bytes */
/* desc: Applies the alpha animation to every entry in the model's list. */
void stage_applyAlphaAnims(int *a)
{
    N *n = *(N **)((char *)a + 24);
    while (n) {
        stage_applyAlphaAnim(n->val);
        n = n->next;
    }
}
