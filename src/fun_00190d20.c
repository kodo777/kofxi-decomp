#include "symbols.h"

/* FUN_00190d20 0x190D20, 80 bytes */
void FUN_00190d20(Task *t)
{
    int s0 = *(int *)t->work & 1;
    FUN_0018fcc0(s0);
    if (g_1d4d918 & 4) {
        FUN_0018feb0(s0);
    }
}
