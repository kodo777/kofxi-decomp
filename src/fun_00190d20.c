#include "symbols.h"

extern void FUN_0018fcc0(int);
extern void FUN_0018feb0(int);

/* FUN_00190d20 0x190D20, 80 bytes */
void FUN_00190d20(int *arg0)
{
    int s0 = **(int **)((char *)arg0 + 16) & 1;
    FUN_0018fcc0(s0);
    if (g_1d4d918 & 4) {
        FUN_0018feb0(s0);
    }
}
