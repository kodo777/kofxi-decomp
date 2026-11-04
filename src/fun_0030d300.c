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

/* FUN_0030d300 0x30D300, 128 bytes */
void FUN_0030d300(int a, TNode *n, int c)
{
    n->info->flags |= 0x10000000;
    if (n->child != 0) {
        FUN_0030d300(a, n->child, c);
    }
    if (n->next != 0) {
        FUN_0030d300(a, n->next, c);
    }
}
