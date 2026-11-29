#include "symbols.h"

/* stage_parseSection2 0x307F20, 160 bytes */
/* desc: Links the second stage file section's 100-byte records into a list. */
void stage_parseSection2(unsigned char **arg0)
{
    unsigned char *p = *arg0;
    unsigned int n = 0;
    Node307 *cur;

    if (*p != 0) {
        cur = g_nodePool;
        g_nodeHead = cur;
        g_nodePool[0].data = p;
        p += 100;
    }
    while (*p != 0) {
        cur->next = &g_nodePool[n + 1];
        g_nodePool[n + 1].prev = cur;
        cur = cur->next;
        cur->data = p;
        p += 100;
        n++;
    }
    if (n >= 470) {
        *(int *)1 = 1;
    }
    *arg0 = p + 4;
}
