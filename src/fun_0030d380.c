#include "symbols.h"

typedef struct N30D380 {
    int pad0;
    int pad4;
    void *next;
    int padC;
    int *sub;
} N30D380;

void stage_stopAnimTree(void *a, void *b, int c);

/* stage_stopAnimNode 0x30D380, 80 bytes */
/* desc: Sets the animation-stopped flag on one node and, for kind 2, on the tree linked from it. */
void stage_stopAnimNode(void *a, N30D380 *n, int kind, int c)
{
    n->sub[9] |= 0x10000000;
    if (kind == 2) {
        if (n->next != 0) {
            stage_stopAnimTree(a, n->next, c);
        }
    }
}
