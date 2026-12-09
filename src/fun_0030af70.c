#include "symbols.h"

extern void stage_calcNodeBaseMatrices(int *p, int v);

/* fun_0030af70 0x30AF70, 96 bytes */
/* desc: After stage data parsing, resets the shared matrix and position and computes the base matrices of the whole node tree from
 * its root. */
void stage_initNodeBaseMatrices(int *p)
{
    FUN_00103cc0(g_1d31f40);
    g_1d31eb0 = 0;
    g_1d31eb4 = 0;
    g_1d31eb8 = 0;
    g_1d31ebc = 0;
    if (*p != 0) {
        stage_calcNodeBaseMatrices(p, *p);
    }
}
