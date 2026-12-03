#include "symbols.h"

/* fun_0030ad50 0x30AD50, 96 bytes */
/* desc: Resets the root matrix and position and computes the transforms of the whole node tree after parsing. */
void stage_initNodeTransforms(int *p)
{
    FUN_00103cc0(g_1d31f40);
    g_1d31eb0 = 0;
    g_1d31eb4 = 0;
    g_1d31eb8 = 0;
    g_1d31ebc = 0;
    if (*p != 0) {
        stage_calcNodeTransforms(p, *p);
    }
}
