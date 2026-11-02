#include "symbols.h"

typedef struct N { int pad0; struct N *next; int *val; } N;
extern void FUN_0030c780(int *a);

/* FUN_0030d2b0 0x30D2B0, 80 bytes */
void FUN_0030d2b0(int *a)
{
    N *n = *(N **)((char *)a + 24);
    while (n) {
        FUN_0030c780(n->val);
        n = n->next;
    }
}
