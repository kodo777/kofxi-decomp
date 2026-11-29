#include "symbols.h"

extern int g_1d347a0[];
extern int stage_findNode(int *a, unsigned char *b);

/* stage_resolveSection7Nodes 0x308A80, 80 bytes */
/* desc: Resolves each seventh section record's name to a node pointer. */
void stage_resolveSection7Nodes(void)
{
    RecNode *n = g_1d347b8;
    if (n != 0) {
        do {
            *(int *)(n->rec + 0x20) = stage_findNode(g_1d347a0, n->rec);
            n = n->next;
        } while (n != 0);
    }
}
