#include "symbols.h"

typedef struct TNode {
    int unk0;
    struct TNode *next;
    struct TNode *child;
    int unkC;
    struct TInfo *info;
} TNode;

struct TInfo {
    char pad[0x24];
    unsigned int flags;
};

/* stage_stopAnimTree 0x30D300, 128 bytes */
/* desc: Sets the animation-stopped flag on a node, its children and its siblings, recursively. */
void stage_stopAnimTree(int a, TNode *n, int c)
{
    n->info->flags |= 0x10000000;
    if (n->child != 0) {
        stage_stopAnimTree(a, n->child, c);
    }
    if (n->next != 0) {
        stage_stopAnimTree(a, n->next, c);
    }
}
