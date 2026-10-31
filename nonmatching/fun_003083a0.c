/* NON-MATCHING best attempt: best 82.3%: target keeps base copy + byte offset + separate &arr[i] pointer (t2/t3/t4) and v1 as node; ours folds them and allocates regs differently; tried base/off, ptr-increment, indexed forms */
#include "symbols.h"

/* FUN_003083a0 0x3083A0, 224 bytes */
void FUN_003083a0(unsigned char **arg)
{
    unsigned char *p;
    RecNode *n;
    RecNode *t;
    RecNode *base;
    unsigned i;
    int off;

    p = *arg;
    i = 0;

    if (*p != 0) {
        n = g_recNodesB;
        g_1d347b8 = n;
        g_recNodesB[0].rec = p;
        *(int *)(p + 0x2c) = (int)(p + *(int *)(p + 0x2c));
        *(int *)(p + 0x30) = (int)(p + *(int *)(p + 0x30));
        p += *(int *)(p + 0x34);
    }
    off = 0;
    base = t = g_recNodesB;
    while (*p != 0) {
        off += 12;
        i++;
        n->next = &g_recNodesB[i];
        g_recNodesB[i].prev = n;
        if (i >= 64) {
            *(int *)1 = 1;
        }
        n = n->next;
        n->next = 0;
        n->rec = p;
        *(int *)(p + 0x2c) = (int)(p + *(int *)(p + 0x2c));
        *(int *)(p + 0x30) = (int)(p + *(int *)(p + 0x30));
        p += *(int *)(p + 0x34);
    }
    *arg = p + 4;
}
