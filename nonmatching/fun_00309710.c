/* NON-MATCHING best attempt: best 97.1%: only reg alloc differs (target keeps 0x200000 in at, sum in v1; ours uses v1/a0). Tried + order, += , unsigned cast, register const local */
#include "symbols.h"

/* FUN_00309710 0x309710, 32 bytes */
void FUN_00309710(void)
{
    register int k = 0x200000;
    g_1d31e58 = g_1d31e50 + k;
    FUN_00309630();
}
