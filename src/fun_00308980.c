#include "symbols.h"

extern int g_1d347a0[];
extern int FUN_003087c0(int *a, unsigned char *b);

/* FUN_00308980 0x308980, 80 bytes */
void FUN_00308980(void)
{
    ListNode *n = g_listHead2;
    if (n != 0) {
        do {
            *(int *)(n->data + 0x20) = FUN_003087c0(g_1d347a0, n->data);
            n = n->next;
        } while (n != 0);
    }
}
