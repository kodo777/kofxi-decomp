#include "symbols.h"

/* stage_parseSection5 0x3081C0, 176 bytes */
/* desc: Links the fifth stage file section's 60-byte records into a list. */
void stage_parseSection5(unsigned char **arg0)
{
    unsigned char *p = *arg0;
    unsigned int n = 0;
    ListNode *cur;

    if (*p != 0) {
        cur = g_listPool;
        g_listHead = cur;
        g_listPool[0].data = p;
        p += 60;
    }
    while (*p != 0) {
        cur->next = &g_listPool[n + 1];
        g_listPool[n + 1].prev = cur;
        if (++n >= 32) {
            *(int *)1 = 1;
        }
        cur = cur->next;
        cur->next = 0;
        cur->data = p;
        p += 60;
    }
    *arg0 = p + 4;
}
