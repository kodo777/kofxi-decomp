/* NON-MATCHING best attempt: best 91.9%: doubly-linked list build; target keeps off(a3)=12k and pool base separate (addu v1,a1,a3) and uses t-regs for cur/n/p; ours strength-reduces pool+off into a1 and uses a-regs. Tried char*/int cast, local decl order. */
#include "symbols.h"

/* FUN_00307f20 0x307F20, 160 bytes */
void FUN_00307f20(unsigned char **arg0)
{
    unsigned char *p = *arg0;
    Node307 *cur;
    unsigned int n = 0;
    Node307 *q;
    Node307 *pool;
    int off;

    if (*p != 0) {
        cur = g_nodePool;
        g_nodeHead = cur;
        g_nodePool[0].data = p;
        p += 100;
    }
    if (*p != 0) {
        off = 0;
        q = g_nodePool;
        pool = q;
        do {
            off += 12;
            n++;
            cur->next = (Node307 *)((char *)pool + off);
            q[1].prev = cur;
            cur = cur->next;
            cur->data = p;
            p += 100;
            q++;
        } while (*p != 0);
    }
    if (n >= 470) {
        *(int *)1 = 1;
    }
    *arg0 = p + 4;
}
