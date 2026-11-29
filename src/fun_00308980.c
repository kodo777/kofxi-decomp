#include "symbols.h"

extern int g_1d347a0[];
extern int stage_findNode(int *a, unsigned char *b);

/* stage_resolveSection4Nodes 0x308980, 80 bytes */
/* desc: Resolves each fourth section record's name to a node pointer. */
void stage_resolveSection4Nodes(void)
{
    ListNode *n = g_listHead2;
    if (n != 0) {
        do {
            *(int *)(n->data + 0x20) = stage_findNode(g_1d347a0, n->data);
            n = n->next;
        } while (n != 0);
    }
}
