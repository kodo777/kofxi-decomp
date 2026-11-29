#include "symbols.h"

/* stage_parseSection3 0x307FC0, 224 bytes */
/* desc: Links the third stage file section's variable-size records into a list and fixes up their offsets. */
void stage_parseSection3(unsigned char **arg0)
{
    unsigned char *p = *arg0;
    unsigned int n = 0;
    RecNode *cur;

    if (*p != 0) {
        cur = g_recNodes;
        g_1d347a8 = cur;
        g_1d35998 = p;
        *(int *)(p + 0x50) = (int)(p + *(int *)(p + 0x50));
        p += *(int *)(g_1d35998 + 0x4c) * 8 + 0x54;
    }
    while (*p != 0) {
        cur->next = &g_recNodes[n + 1];
        g_recNodes[n + 1].prev = cur;
        n++;
        cur = cur->next;
        cur->next = 0;
        cur->rec = p;
        *(int *)(p + 0x50) = (int)(p + *(int *)(p + 0x50));
        p += *(int *)(cur->rec + 0x4c) * 8 + 0x54;
    }
    if (n >= 190) {
        *(int *)1 = 1;
    }
    *arg0 = p + 4;
}
