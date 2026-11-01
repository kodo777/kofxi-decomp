#include "symbols.h"

/* FUN_003080a0 0x3080A0, 288 bytes */
void FUN_003080a0(unsigned char **arg0)
{
    unsigned char *p = *arg0;
    unsigned int n = 0;
    ListNode *cur;

    while ((unsigned int)p & 0xf) {
        p++;
    }
    if (*p != 0) {
        cur = g_listPool2;
        g_listHead2 = cur;
        g_listPool2[0].data = p;
        *(int *)(p + 0x2c) = (int)(p + *(int *)(p + 0x2c));
        p += *(int *)(g_listPool2[0].data + 0x24) * 0x60 + 0x30;
    }
    while (*p != 0) {
        cur->next = &g_listPool2[n + 1];
        g_listPool2[n + 1].prev = cur;
        n++;
        cur = cur->next;
        cur->next = 0;
        cur->data = p;
        *(int *)(p + 0x2c) = (int)(p + *(int *)(p + 0x2c));
        p += *(int *)(cur->data + 0x24) * 0x60 + 0x30;
    }
    if (n >= 100) {
        *(int *)1 = 1;
    }
    *arg0 = p + 4;
}
