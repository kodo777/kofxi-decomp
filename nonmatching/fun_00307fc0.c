/* NON-MATCHING best attempt: best 89.5%: loop strength-reduction differs (target keeps separate byte offset t2 + base copy t0 + pointer t1, extra beqz guard and 'addu a3,t0,t2'); tried array index, q[1].prev pointer walk, byte offset var, b=q copy */
#include "symbols.h"

/* FUN_00307fc0 0x307FC0, 224 bytes */
void FUN_00307fc0(unsigned char **arg)
{
    unsigned char *p = *arg;
    RecNode *n;
    RecNode *q;
    RecNode *b;
    int off = 0;
    unsigned i = 0;

    if (*p != 0) {
        n = g_recNodes;
        g_1d347a8 = n;
        g_1d35998 = p;
        *(int *)(p + 0x50) += (int)p;
        p += *(int *)(g_1d35998 + 0x4c) * 8 + 0x54;
    }
    q = g_recNodes;
    b = q;
    while (*p != 0) {
        off += 12;
        i++;
        n->next = (RecNode *)((char *)b + off);
        q[1].prev = n;
        n = n->next;
        n->next = 0;
        n->rec = p;
        *(int *)(p + 0x50) += (int)p;
        p += *(int *)(n->rec + 0x4c) * 8 + 0x54;
        q++;
    }
    if (i >= 190) {
        *(volatile int *)1 = 1;
    }
    *arg = p + 4;
}
