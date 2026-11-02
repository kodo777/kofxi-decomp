#include "symbols.h"

extern int g_1d347a0[];
extern int FUN_003087c0(int *a, unsigned char *b);

/* FUN_00308a80 0x308A80, 80 bytes */
void FUN_00308a80(void)
{
    RecNode *n = g_1d347b8;
    if (n != 0) {
        do {
            *(int *)(n->rec + 0x20) = FUN_003087c0(g_1d347a0, n->rec);
            n = n->next;
        } while (n != 0);
    }
}
