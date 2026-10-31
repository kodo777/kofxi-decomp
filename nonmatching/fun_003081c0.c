/* NON-MATCHING best attempt: best 92.1%: register allocation differs (target uses $12.. for p, separate fixed base copy a3=t0 plus moving cursor t0 and byte offset t1; CW merges base/cursor and picks other regs). Tried base copy inside/outside loop, decl order of locals. */
#include "symbols.h"

/* FUN_003081c0 0x3081C0, 176 bytes */
void FUN_003081c0(unsigned char **arg0)
{
    unsigned char *p = *arg0;
    unsigned int i = 0;
    ListNode *n;

    if (*p != 0) {
        n = g_listPool;
        g_listHead = n;
        g_listPool[0].data = p;
        p += 60;
    }
    if (*p != 0) {
        ListNode *q = g_listPool;
        int off = 0;
        ListNode *base = q;
        do {
            off += 20;
            i++;
            n->next = (ListNode *)((char *)base + off);
            q[1].prev = n;
            q++;
            if (i >= 32) {
                *(int *)1 = 1;
            }
            n = n->next;
            n->next = 0;
            n->data = p;
            p += 60;
        } while (*p != 0);
    }
    *arg0 = p + 4;
}
