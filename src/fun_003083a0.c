#include "symbols.h"

/* stage_parseSection7 0x3083A0, 224 bytes */
/* desc: Links the seventh stage file section's variable-size records into a list and fixes up their offsets. */
void stage_parseSection7(unsigned char **arg0)
{
    unsigned char *p = *arg0;
    unsigned int n = 0;
    RecNode *cur;

    if (*p != 0) {
        cur = g_recNodesB;
        g_1d347b8 = cur;
        g_recNodesB[0].rec = p;
        *(int *)(p + 0x2c) = (int)(p + *(int *)(p + 0x2c));
        *(int *)(p + 0x30) = (int)(p + *(int *)(p + 0x30));
        p += *(int *)(p + 0x34);
    }
    while (*p != 0) {
        cur->next = &g_recNodesB[n + 1];
        g_recNodesB[n + 1].prev = cur;
        n++;
        if (n >= 64) {
            *(int *)1 = 1;
        }
        cur = cur->next;
        cur->next = 0;
        cur->rec = p;
        *(int *)(p + 0x2c) = (int)(p + *(int *)(p + 0x2c));
        *(int *)(p + 0x30) = (int)(p + *(int *)(p + 0x30));
        p += *(int *)(p + 0x34);
    }
    *arg0 = p + 4;
}
